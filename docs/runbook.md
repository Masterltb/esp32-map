# Runbook — thử nghiệm đầu tiên trên board

## 1. Chuẩn bị web (máy tính)
1. Redis: tạo database Upstash miễn phí → lấy `REDIS_URL` dạng `rediss://default:...@...upstash.io:6379`.
2. Google Cloud: bật **Maps Static API**, tạo API key (giới hạn theo API này).
3. Tạo `web/.env.local`:
   ```
   GOOGLE_MAPS_API_KEY=...
   REDIS_URL=rediss://...
   AUTH_SECRET=<chuỗi ngẫu nhiên >= 32 ký tự>
   OWNER_PASSWORD_HASH=<kết quả npm run hash-password>   # ký tự $ phải viết thành \$
   ```
4. `cd web && npm run dev -- -H 0.0.0.0` (cho ESP32 truy cập qua LAN).
5. `npm run seed-device -- esp32-01 10.7769 106.7009 14` → ghi lại **token** (chỉ hiện một lần).
6. Kiểm tra: `curl -H "Authorization: Bearer <token>" http://localhost:3000/api/device/esp32-01/map.jpg -o map.jpg` → mở map.jpg phải thấy bản đồ 320x240.
7. Cho phép cổng 3000 qua tường lửa Windows (PowerShell quản trị): `New-NetFirewallRule -DisplayName "next-dev" -Direction Inbound -Protocol TCP -LocalPort 3000 -Action Allow`

## 2. Nạp firmware
1. Cắm board bằng USB (nếu không thấy cổng COM: cài driver CH340).
2. `cd firmware && pio run -e cyd28 -t upload` (nếu treo ở "Connecting...": giữ nút BOOT, bấm RESET, thả).
3. `pio device monitor` để xem log.

## 3. Cấu hình trên board
1. Màn hình hiện "Join: ESP32-Map-Setup" → điện thoại nối Wi‑Fi đó (cổng cấu hình tự mở; nếu không, vào 192.168.4.1).
2. Chọn Wi‑Fi nhà (2.4GHz), nhập Server URL `http://<IP-máy-tính>:3000` (xem `ipconfig`), Device ID `esp32-01`, token ở bước 1.5. Save.
3. Board khởi động lại, hiện "Loading map..." rồi bản đồ + chấm xanh.

## Sự cố thường gặp
| Triệu chứng | Nguyên nhân / cách xử lý |
|---|---|
| "Map unavailable — HTTP 0" | Không tới được server: sai IP, tường lửa, khác mạng Wi‑Fi |
| HTTP 401 | Sai Device ID/token → giữ BOOT khi board đang chạy tới khi hiện "Resetting..." (đừng giữ lúc cấp nguồn), rồi nhập lại |
| HTTP 502 | Google từ chối: key sai hoặc chưa bật Static Maps / chưa bật billing |
| HTTP 0 với https | Chưa đồng bộ giờ NTP, hoặc cert root không khớp → chạy lại `node scripts/gen-root-ca.mjs`, build lại |
| Ảnh méo màu | Thử đổi `TJpgDec.setSwapBytes(false)` trong `drivers/display.cpp` |
| Màn đen | Thử `-DILI9341_DRIVER` thay `-DILI9341_2_DRIVER` trong platformio.ini (một số lô board khác nhau) |
| Màu đảo ngược | Thêm `-DTFT_INVERSION_ON` |
