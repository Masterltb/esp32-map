# ADR 0003 — PlatformIO + TFT_eSPI (chưa dùng LVGL)

**Trạng thái**: Chấp nhận (xét lại khi UI phức tạp)

**Bối cảnh**: Màn chính là một ảnh toàn màn hình + vài overlay (trạng thái, nút). LVGL tốn ~100KB+ RAM và thời gian cấu hình.

**Quyết định**: PlatformIO (build lặp lại được, test native, CI), TFT_eSPI + TJpg_Decoder + XPT2046_Touchscreen. Giao diện qua interface `Screen` để sau này thay bằng LVGL mà không đụng logic.

**Hệ quả**: (+) nhẹ, nhanh, dễ CI. (−) tự vẽ widget; chấp nhận cho giai đoạn 1–2.
