# Kiến trúc

## Vấn đề cốt lõi
ESP32 (~320KB RAM, không có JS engine) **không thể chạy Google Maps**. Giải pháp: server dựng bản đồ thành **ảnh JPEG 320x240** và ESP32 chỉ tải + giải mã + vẽ.

```
 Điện thoại ──(HTTPS)──► Web (Next.js, Vercel) ──► Redis (Upstash): device, config
                              │
                              ├─ GET /api/device/:id/map.jpg ──► Google Static Maps API
                              │        (resize/nén bằng sharp, cache CDN theo hash config)
                              ▼
 ESP32 (CYD 2.8") ──(HTTPS, poll)──► /api/device/:id/config  (ETag)
                  ──(HTTPS)──────► /api/device/:id/map.jpg
                  ──(HTTPS, push)─► /api/device/:id/status   (vị trí GPS, RSSI, heap, fw)
```

## Thành phần
**Web (`web/`)** — Next.js App Router, TypeScript strict, CSS thuần, mobile-first (PWA cài được lên màn hình chính).
- Màn hình: danh sách thiết bị → chi tiết (xem trước đúng ảnh ESP32 đang hiển thị, tâm bản đồ, zoom, kiểu map, marker, chu kỳ làm mới, độ sáng) → ghép cặp thiết bị mới.
- Auth: một chủ sở hữu, mật khẩu bcrypt + cookie JWT httpOnly (`jose`, 7 ngày) cho giai đoạn 1; mở rộng nhiều user sau.
- Lưu trữ: Upstash Redis (Vercel Marketplace) — đơn giản, đủ cho cấu hình nhỏ.
- Map proxy: giữ API key phía server, cache theo `hash(config hiển thị)`.

**Firmware (`firmware/`)** — PlatformIO, Arduino-ESP32, TFT_eSPI + TJpg_Decoder, XPT2046 touch.
- State machine: `Boot → WifiProvision (captive portal) → Pairing → MapScreen ⇄ SettingsScreen`.
- Chạm: kéo = dịch tâm, chạm đúp = zoom (gửi lệnh lên server qua `/status`/`/command` hoặc đổi cục bộ rồi đồng bộ).
- OTA firmware qua web (giai đoạn sau).

## Quyết định chính (xem ADR)
- 0001: Dựng bản đồ phía server, ESP32 chỉ nhận JPEG.
- 0002: ESP32 chủ động poll (pull) — không cần WebSocket, hợp serverless Vercel.
- 0003: PlatformIO + TFT_eSPI (nhẹ, ổn định) thay vì LVGL ở giai đoạn đầu; LVGL xét lại cho UI phức tạp.

## Ràng buộc phần cứng (ESP32-2432S028R)
| Thành phần | Chân |
|---|---|
| TFT ILI9341 | MISO 12, MOSI 13, SCLK 14, CS 15, DC 2, RST −1, BL 21 |
| Touch XPT2046 | CLK 25, MOSI 32, MISO 39, CS 33, IRQ 36 |
| RGB LED | R 4, G 16, B 17 (active low) |
| SD | CS 5 (chia sẻ bus riêng) |
Màn hình 320x240 landscape (rotation 1). Ảnh JPEG baseline, ≤ 40KB để tải < 1s qua Wi‑Fi.

## Giới hạn & rủi ro
- Google Static Maps tính phí theo request → cache + giới hạn tần suất (mặc định làm mới 60s, tối thiểu 15s).
- TLS trên ESP32 tốn RAM: dùng `WiFiClientSecure` với CA bundle; tránh giữ nhiều kết nối.
- Vercel function: sharp chạy được, giới hạn thời gian/bộ nhớ → ảnh nguồn 640x480 (scale=1), resize xuống 320x240.
- Điều khoản Google: dùng Static Maps API qua server của bạn là hợp lệ; không lưu ảnh dài hạn.
