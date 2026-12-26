# AGENTS.md — Luật làm việc cho người và AI agent

Dự án: **ESP32 Map Display** — màn hình ESP32-2432S028R (2.8" ILI9341 240x320, cảm ứng XPT2046) hiển thị bản đồ Google, cùng web quản lý trên mobile (Next.js, deploy Vercel).

Đọc trước khi sửa code: `docs/architecture.md` → `docs/harness.md` → `docs/contracts/`.

## Cấu trúc repo
```
web/        Next.js (App Router, TS strict) — UI mobile + API route (Vercel)
firmware/   ESP32 (PlatformIO, Arduino framework, C++17)
contracts/  JSON Schema dùng chung — NGUỒN SỰ THẬT duy nhất cho web ↔ firmware
docs/       kiến trúc, ADR, quy trình, runbook, roadmap
scripts/    check.sh (cổng kiểm tra), tiện ích
```

## Quy tắc bất biến
1. **Contract-first**: đổi giao tiếp web↔ESP32 = sửa `contracts/*.schema.json` + `docs/contracts/` TRƯỚC, rồi mới sửa code hai phía. Tăng `schemaVersion` nếu phá tương thích.
2. **Secret không bao giờ vào firmware hay git.** Google API key chỉ nằm ở env của Vercel. ESP32 chỉ giữ `deviceId` + `deviceToken`.
3. **Firmware ngu, server thông minh**: ESP32 chỉ lấy ảnh JPEG đã dựng sẵn 320x240 và vẽ. Mọi logic bản đồ (zoom, marker, style, cache) ở server.
4. **Mỗi tính năng = 1 module độc lập** (web: `web/src/features/<name>`, firmware: `firmware/src/features/<name>`). Không import chéo giữa feature; chỉ qua `core/` hoặc `lib/`.
5. **Không quá**: hàm > 40 dòng, file > 300 dòng, tham số > 4, lồng > 3 cấp. Vượt thì tách.
6. **Không dùng `any`**, không bỏ qua lỗi (`catch {}` rỗng bị cấm). Firmware: không cấp phát heap trong vòng lặp nóng, không `String` trong đường dẫn lặp.
7. Mọi dữ liệu từ ngoài (request, env, JSON từ server) phải validate (web: zod; firmware: kiểm tra độ dài/kiểu trước khi dùng).
8. Commit theo Conventional Commits (`feat(web): …`, `fix(fw): …`).

## Cổng bắt buộc trước khi báo "xong"
Chạy `scripts/check.sh` và nó phải xanh. Chi tiết định nghĩa hoàn thành: `docs/harness.md#definition-of-done`.

## Cách thêm tính năng mới
Xem `docs/harness.md#thêm-tính-năng` (checklist 8 bước cho web + firmware).
