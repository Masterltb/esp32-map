# Roadmap

Mỗi milestone kết thúc bằng demo chạy được + `scripts/check.sh` xanh.

- **M0 — Harness** ✅ tài liệu, contract, ADR, CI, cổng kiểm tra (repo này)
- **M1 — Web nền tảng** ✅ (chờ deploy Vercel): khởi tạo Next.js, `lib/env`, redis, auth chủ sở hữu, deploy Vercel preview
- **M2 — Map proxy** ✅ (cần thử với API key thật): `GET /map.jpg` (Static Maps → sharp → JPEG 320x240, ETag, cache), test contract
- **M3 — Firmware tối thiểu** ✅ (build OK, chưa thử trên board): Wi‑Fi (captive portal), tải `map.jpg`, vẽ toàn màn hình, backoff khi lỗi
- **M4 — Quản lý thiết bị**: UI mobile (tâm, zoom, kiểu map, marker, chu kỳ), ghép cặp bằng mã 6 số, xem trước
- **M5 — Cảm ứng**: kéo/zoom trên ESP32, đồng bộ lên server, `POST /status`
- **M6 — Vận hành**: OTA firmware, giám sát (heap/RSSI), giới hạn quota Google, PWA
- **Ý tưởng sau**: thời tiết, tuyến đường, GPS module, nhiều user, chế độ xoay nhiều màn
