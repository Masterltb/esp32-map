# Device API v1

Base: `https://<app>.vercel.app/api/device/{deviceId}`
Auth: header `Authorization: Bearer <deviceToken>` (token cấp khi ghép cặp, lưu NVS trên ESP32).
Schema nguồn: `contracts/*.schema.json`. Fixture: `contracts/fixtures/`.

| Method | Path | Mô tả |
|---|---|---|
| GET | `/config` | Trả `DeviceConfig`. Hỗ trợ `If-None-Match` → `304`. |
| GET | `/map.jpg` | JPEG 320x240 baseline theo config hiện tại. `Cache-Control` + `ETag`. |
| POST | `/status` | ESP32 báo `DeviceStatus` (RSSI, heap, fw, uptime, tọa độ nếu có). |
| POST | `/pair` | (không cần token) đổi `pairingCode` 6 số lấy `deviceId` + `deviceToken`. |

## Lỗi
JSON `{ "error": { "code": "string", "message": "string" } }` + HTTP status đúng nghĩa
(`401` token sai, `404` thiết bị không tồn tại, `429` vượt giới hạn, `502` Google lỗi).
ESP32 khi lỗi: giữ ảnh cũ trên màn hình, hiện chấm trạng thái, retry với exponential backoff (tối đa 5 phút).

## Tương thích
- `schemaVersion` trong `DeviceConfig`. Firmware bỏ qua field lạ; server không xoá field cũ trong cùng major.
- Thêm field = optional + có default. Phá tương thích = tăng version + ADR.
