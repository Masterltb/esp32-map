#!/usr/bin/env bash
# Cổng kiểm tra duy nhất: chạy local và trong CI. Xanh mới được báo "xong".
set -euo pipefail
cd "$(dirname "$0")/.."

step() { printf '\n\033[1;36m==> %s\033[0m\n' "$1"; }
fail() { printf '\033[1;31mFAIL: %s\033[0m\n' "$1"; exit 1; }

step "Quét secret trong firmware/ và web/ (không để key lọt vào repo)"
if grep -rEn 'AIza[0-9A-Za-z_-]{35}' --exclude-dir=node_modules --exclude-dir=.next --exclude-dir=.pio firmware web 2>/dev/null; then
  fail "Phát hiện Google API key trong mã nguồn"
fi

if [ -f web/package.json ]; then
  step "Web: cài dependency"
  (cd web && npm ci)
  step "Contract: fixture hợp lệ/không hợp lệ"
  (cd web && npm run --if-present test:contracts)
  step "Web: lint + typecheck + test + build"
  (cd web && npm run lint && npm run typecheck && npm test --if-present && npm run build)
else
  echo "(web/ chưa khởi tạo — bỏ qua)"
fi

if [ -f firmware/src/main.cpp ]; then
  step "Firmware: test native + build"
  if command -v g++ >/dev/null 2>&1; then
    (cd firmware && pio test -e native)
  elif [ -n "${CI:-}" ]; then
    fail "g++ is required for native firmware tests in CI"
  else
    echo "WARN: g++ not found — native firmware tests skipped locally (CI runs them)"
  fi
  (cd firmware && pio run -e cyd28)
else
  echo "(firmware/src chưa khởi tạo — bỏ qua)"
fi

printf '\n\033[1;32mALL GATES PASSED\033[0m\n'
