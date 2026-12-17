from fastapi import Depends, FastAPI, Header, HTTPException, WebSocket, WebSocketDisconnect, status

from .auth import SingleOwnerAuthService
from .commands import CommandLifecycleService
from .config import CloudSettings
from .models import (
    DeviceAckRequest,
    OwnerLoginRequest,
    OwnerRegisterRequest,
    PairingConfirmRequest,
    PairingStartRequest,
    RemoteCommandRequest,
    ReportedStateUpdate,
)
from .mqtt_bridge import MqttTlsBridge
from .pairing import DevicePairingService
from .state_sync import StateSyncService


def create_app(settings: CloudSettings | None = None) -> FastAPI:
    cfg = settings or CloudSettings()
    app = FastAPI(title="LED Control System Cloud Gateway", version="0.6.0")

    auth_svc = SingleOwnerAuthService(cfg.jwt_secret, cfg.token_ttl_seconds)
    pairing_svc = DevicePairingService(cfg.pairing_ttl_seconds, cfg.pairing_max_attempts)
    cmd_svc = CommandLifecycleService()
    state_svc = StateSyncService()
    mqtt_bridge = MqttTlsBridge()
    ws_clients: list[WebSocket] = []

    def require_owner(authorization: str = Header(default="")) -> str:
        if not authorization.startswith("Bearer "):
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Missing Bearer token.")
        return auth_svc.verify_access_token(authorization[7:])

    def require_device(device_id: str, x_device_token: str = Header(default="")) -> str:
        if not pairing_svc.verify_device_token(device_id, x_device_token):
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Invalid device token.")
        return device_id

    @app.get("/api/cloud/v1/health")
    def health():
        return {"status": "ok", "env": cfg.env}

    @app.post("/api/cloud/v1/auth/register")
    def register(req: OwnerRegisterRequest):
        owner = auth_svc.register_owner(req.email, req.password, req.display_name)
        return {"id": owner.owner_id, "email": owner.email, "display_name": owner.display_name}

    @app.post("/api/cloud/v1/auth/login")
    def login(req: OwnerLoginRequest):
        return auth_svc.login(req.email, req.password)

    @app.post("/api/cloud/v1/auth/refresh")
    def refresh(authorization: str = Header(default="")):
        if not authorization.startswith("Bearer "):
            raise HTTPException(status_code=401, detail="Missing Bearer token.")
        return auth_svc.refresh(authorization[7:])

    @app.post("/api/cloud/v1/auth/logout")
    def logout(authorization: str = Header(default="")):
        if authorization.startswith("Bearer "):
            auth_svc.logout(authorization[7:])
        return {"logged_out": True}

    @app.post("/api/cloud/v1/pairing/start")
    def pairing_start(req: PairingStartRequest, owner_id: str = Depends(require_owner)):
        return pairing_svc.start_pairing(owner_id, req.device_id)

    @app.post("/api/cloud/v1/pairing/confirm")
    def pairing_confirm(req: PairingConfirmRequest, owner_id: str = Depends(require_owner)):
        res = pairing_svc.confirm_pairing(owner_id, req.device_id, req.pairing_code)
        state_svc.get_or_create(req.device_id)
        return res

    @app.post("/api/cloud/v1/devices/{device_id}/revoke")
    def revoke_device(device_id: str, owner_id: str = Depends(require_owner)):
        pairing_svc.revoke_device(owner_id, device_id)
        state_svc.set_presence(device_id, online=False, mqtt_connected=False)
        return {"device_id": device_id, "revoked": True}

    @app.get("/api/cloud/v1/devices/{device_id}/state")
    def get_device_state(device_id: str, owner_id: str = Depends(require_owner)):
        pairing_svc.assert_owner(owner_id, device_id)
        shadow = state_svc.get_or_create(device_id)
        return {
            "device_id": device_id,
            "online": state_svc.is_online(device_id),
            "mqtt_connected": shadow.mqtt_connected,
            "firmware_version": shadow.firmware_version,
            "desired_state": shadow.desired_state,
            "reported_state": shadow.reported_state,
            "reported_revision": shadow.reported_revision,
            "last_seen_at": shadow.last_seen_at,
        }

    @app.post("/api/cloud/v1/devices/{device_id}/commands")
    def send_command(
        device_id: str,
        req: RemoteCommandRequest,
        owner_id: str = Depends(require_owner),
    ):
        pairing_svc.assert_owner(owner_id, device_id)
        online = state_svc.is_online(device_id)
        state_svc.update_desired(device_id, req.payload)
        rec = cmd_svc.submit(
            command_id=req.command_id,
            device_id=device_id,
            owner_id=owner_id,
            command_type=req.command_type,
            payload=req.payload,
            ttl_seconds=req.ttl_seconds,
            device_online=online,
        )
        if online:
            mqtt_bridge.publish_command(
                device_id,
                {"command_id": rec.command_id, "type": rec.command_type, "payload": rec.payload},
            )
        return {
            "command_id": rec.command_id,
            "status": rec.status.value,
            "history": rec.history,
            "error_message": rec.error_message,
        }

    @app.post("/api/cloud/v1/devices/{device_id}/reported")
    async def device_report_state(
        device_id: str,
        req: ReportedStateUpdate,
        _auth_dev: str = Depends(require_device),
    ):
        accepted = state_svc.apply_reported(
            device_id, req.reported_state, req.reported_revision, req.firmware_version
        )
        if accepted:
            for ws in list(ws_clients):
                try:
                    await ws.send_json(
                        {
                            "type": "reported_state",
                            "device_id": device_id,
                            "reported_revision": req.reported_revision,
                            "reported_state": req.reported_state,
                        }
                    )
                except Exception:
                    ws_clients.remove(ws)
        return {"accepted": accepted}

    @app.post("/api/cloud/v1/devices/{device_id}/ack")
    def device_ack_command(
        device_id: str,
        req: DeviceAckRequest,
        _auth_dev: str = Depends(require_device),
    ):
        rec = cmd_svc.acknowledge(device_id, req.command_id, req.status, req.error_message)
        return {"command_id": rec.command_id, "status": rec.status.value}

    @app.websocket("/ws/cloud")
    async def cloud_ws(websocket: WebSocket):
        token = websocket.query_params.get("token", "")
        try:
            auth_svc.verify_access_token(token)
        except HTTPException:
            await websocket.close(code=1008)
            return
        await websocket.accept()
        ws_clients.append(websocket)
        try:
            while True:
                await websocket.receive_text()
        except WebSocketDisconnect:
            if websocket in ws_clients:
                ws_clients.remove(websocket)

    app.state.auth = auth_svc
    app.state.pairing = pairing_svc
    app.state.commands = cmd_svc
    app.state.state_sync = state_svc
    app.state.mqtt = mqtt_bridge
    return app


app = create_app()
