# ADR 0001 — Dựng bản đồ phía server, ESP32 chỉ hiển thị JPEG

**Trạng thái**: Chấp nhận

**Bối cảnh**: Google Maps JS không chạy được trên ESP32. Tile vector/raster tự ghép trên MCU tốn RAM, phức tạp, vi phạm điều khoản.

**Quyết định**: Server gọi Google Static Maps API, resize/nén bằng `sharp` thành JPEG baseline 320x240, ESP32 tải qua HTTPS và giải mã bằng TJpg_Decoder.

**Hệ quả**: (+) firmware nhỏ, API key an toàn, đổi style/marker không cần flash lại. (−) phụ thuộc mạng, tốn quota API → cache theo hash config, giới hạn tần suất.
