"use client";

import { useActionState } from "react";
import { login, type LoginState } from "@/features/auth/actions";

export function LoginForm() {
  const [state, action, pending] = useActionState<LoginState, FormData>(login, {});
  return (
    <form action={action} className="card">
      <input name="password" type="password" placeholder="Mật khẩu" autoComplete="current-password" required />
      {state.error && <p className="error">{state.error}</p>}
      <button type="submit" disabled={pending}>{pending ? "Đang vào…" : "Vào"}</button>
    </form>
  );
}
