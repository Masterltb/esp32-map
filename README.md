# ESP32 Map Display

Hiển thị Google Map trên ESP32-2432S028R (2.8" 320x240) và quản lý qua web mobile deploy Vercel.

- Kiến trúc: [docs/architecture.md](docs/architecture.md)
- Quy trình harness & Definition of Done: [docs/harness.md](docs/harness.md)
- Contract web↔ESP32: [docs/contracts/device-api.md](docs/contracts/device-api.md)
- Luật cho người/AI: [AGENTS.md](AGENTS.md)
- Lộ trình: [docs/roadmap.md](docs/roadmap.md)

## Bắt đầu
1. `git init`, copy `.env.example` → `web/.env.local`, điền biến.
2. Cài: Node 22, Python 3 + `pip install platformio`.
3. Tạo hash mật khẩu: `cd web && npm run hash-password -- "mật khẩu"` → `OWNER_PASSWORD_HASH` (nhớ bọc dấu `'` hoặc escape ký tự `$` trong .env).
4. Chạy dev: `cd web && npm i && npm run dev`.
5. Trước mỗi PR: `bash scripts/check.sh`.

## Deploy Vercel
Import repo, đặt **Root Directory = `web`**, thêm env từ `.env.example`, gắn Upstash Redis từ Marketplace.
