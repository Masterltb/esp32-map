# Firmware (ESP32-2432S028R)

```
src/main.cpp              chỉ wiring: setup()/loop()
src/app/                  Screen interface, settings_store (NVS)
src/features/map/         MapScreen: poll → vẽ → backoff
src/drivers/display.*     TFT_eSPI + TJpg_Decoder, đèn nền PWM, chấm trạng thái
src/drivers/reset_button.* nút BOOT giữ lâu để đặt lại
src/net/                  wifi_provision (captive portal), map_client (HTTPS + ETag)
lib/core/                 logic thuần C++ (backoff, map_url, jpeg_check, long_press) — test native
test/test_core/           Unity tests
include/config.h          hằng số; include/root_ca.h được sinh bởi scripts/gen-root-ca.mjs
```

## Lệnh
```
pio run -e cyd28            # build
pio run -e cyd28 -t upload  # nạp
pio test -e native          # test logic thuần (cần g++; CI chạy)
pio device monitor          # xem log
```

## Lần đầu dùng
1. Nạp firmware. Màn hình hiện "Join: ESP32-Map-Setup".
2. Dùng điện thoại nối Wi‑Fi `ESP32-Map-Setup` → cổng cấu hình mở ra.
3. Chọn Wi‑Fi nhà, nhập **Server URL** (vd `https://xxx.vercel.app`), **Device ID**, **Device token** (từ `npm run seed-device`).
4. Thiết bị tự khởi động lại, tải và vẽ bản đồ mỗi 60s.
- Đặt lại: khi màn hình bản đồ đang chạy, giữ nút **BOOT** tới khi hiện "Resetting..." (khoảng 3 giây, lâu hơn nếu đang tải ảnh) rồi thả ra; xóa Wi‑Fi + cấu hình. Đừng giữ BOOT lúc cấp nguồn: ESP32 sẽ vào chế độ nạp firmware.
- Dev cục bộ: Server URL dạng `http://192.168.x.x:3000` chạy HTTP thường.

## Chấm trạng thái (góc phải trên)
Xanh = mới · Cam = đang giữ ảnh cũ do lỗi mạng/server · Đỏ = lỗi giải mã.
Lỗi → backoff 5s, 10s, 20s… tối đa 5 phút; ảnh cũ vẫn hiển thị.

## Ghi chú
- TLS xác thực bằng root ISRG/GTS nhúng sẵn và cần giờ thực (NTP). Nếu đổi nhà cung cấp chứng chỉ: `node scripts/gen-root-ca.mjs`.
- Cảm ứng (XPT2046) thêm ở M5, dùng bus SPI riêng.
