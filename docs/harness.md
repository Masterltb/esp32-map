# Harness — quy trình kỹ thuật

Harness = tập hợp ràng buộc + kiểm tra tự động giúp người/AI làm đúng ngay từ đầu và phát hiện sai sớm.

## Vòng lặp làm việc (mỗi thay đổi)
1. **Spec**: viết 5–10 dòng vào issue/PR: mục tiêu, tiêu chí chấp nhận, ảnh hưởng contract.
2. **Contract**: sửa `contracts/` + `docs/contracts/` nếu đụng web↔firmware.
3. **Test trước/đồng thời**: web (vitest), firmware logic thuần (PlatformIO `native` test).
4. **Implement** trong đúng module feature.
5. **`scripts/check.sh`** phải xanh.
6. **Verify thật**: web trên điện thoại (Vercel preview), firmware trên board (xem runbook).
7. **PR** theo template; CI xanh mới merge.

## Các lớp kiểm tra (gates)
| Gate | Web | Firmware |
|---|---|---|
| Format/Lint | eslint + prettier | clang-format (`.clang-format`) |
| Type | `tsc --noEmit` strict | build `-Wall -Wextra -Werror` |
| Unit test | vitest | PlatformIO `native` (logic không phụ thuộc phần cứng) |
| Contract | validate response API bằng JSON Schema | parser kiểm thử với fixture JSON trong `contracts/fixtures/` |
| Build | `next build` | `pio run -e cyd28` |
| Bảo mật | `npm audit --omit=dev`, quét secret | kiểm tra không có key trong `firmware/` |

## Definition of Done
- [ ] `scripts/check.sh` xanh, CI xanh
- [ ] Có test cho logic mới (và fixture nếu đụng contract)
- [ ] Contract + docs cập nhật cùng PR
- [ ] Không secret, không `console.log`/`Serial.print` debug thừa (dùng logger)
- [ ] Lỗi có xử lý + thông báo rõ ràng cho người dùng/log
- [ ] Đã thử trên thiết bị thật nếu đụng firmware; đã thử trên mobile nếu đụng UI
- [ ] Ảnh/video ngắn trong PR cho thay đổi UI hoặc màn hình ESP32

## Thêm tính năng
Ví dụ: "hiển thị thời tiết lên màn hình".
1. Viết ADR nếu có quyết định kiến trúc (`docs/adr/`).
2. Thêm field vào `contracts/device-config.schema.json` (optional trước, tăng `schemaVersion` nếu bắt buộc).
3. Web: `web/src/features/<name>/{api,service,ui,schema}.ts(x)` + route mỏng ở `app/`.
4. Server: service thuần, nhận dependency qua tham số (dễ mock test).
5. Firmware: `firmware/src/features/<name>/` implement interface `Screen` (`onEnter/onTick/onTouch/onExit`) rồi đăng ký trong `screen_registry.cpp`.
6. Test + fixture.
7. Chạy `scripts/check.sh`.
8. Cập nhật `docs/roadmap.md` và README nếu có thao tác mới.

## Quy ước đặt tên & phân lớp
- Web: `app/` (route mỏng) → `features/` (nghiệp vụ) → `lib/` (hạ tầng: redis, google, env). Chiều phụ thuộc một chiều.
- Firmware: `main.cpp` (chỉ wiring) → `app/` (state machine, screen registry) → `features/` → `drivers/`+`net/` (HAL). Logic thuần tách khỏi Arduino để test native.
- Cấu hình môi trường chỉ đọc qua `web/src/lib/env.ts` (validate bằng zod) và `firmware/include/config.h`.

## Ghi nhận quyết định
Mọi quyết định khó đảo ngược → ADR (`docs/adr/NNNN-*.md`), ngắn: bối cảnh, quyết định, hệ quả.
