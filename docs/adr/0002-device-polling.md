# ADR 0002 — ESP32 poll server (pull), không dùng WebSocket

**Trạng thái**: Chấp nhận

**Bối cảnh**: Vercel serverless không giữ kết nối dài. ESP32 cần cơ chế nhận cấu hình mới.

**Quyết định**: ESP32 gọi `GET /config` định kỳ với `If-None-Match`; `304` gần như miễn phí. Chu kỳ = `refreshSeconds`. Thay đổi từ web có hiệu lực ở lần poll kế tiếp (≤ chu kỳ).

**Hệ quả**: (+) đơn giản, chịu mất mạng tốt, tiết kiệm RAM. (−) độ trễ tối đa bằng chu kỳ; nếu cần tức thời, xét SSE/MQTT (ADR mới).
