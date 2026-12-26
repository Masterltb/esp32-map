"use server";

import { cookies } from "next/headers";
import { redirect } from "next/navigation";
import { z } from "zod";
import { getEnv } from "@/lib/env";
import { SESSION_COOKIE, SESSION_TTL_SECONDS, signSession } from "@/lib/session";
import { verifyOwnerPassword } from "./service";

const loginSchema = z.object({ password: z.string().min(1).max(200) });

export interface LoginState {
  error?: string;
}

export async function login(_prev: LoginState, form: FormData): Promise<LoginState> {
  const parsed = loginSchema.safeParse({ password: form.get("password") });
  const env = getEnv();
  if (!parsed.success || !(await verifyOwnerPassword(parsed.data.password, env.OWNER_PASSWORD_HASH))) {
    return { error: "Sai mật khẩu" };
  }
  (await cookies()).set(SESSION_COOKIE, await signSession(env.AUTH_SECRET), {
    httpOnly: true,
    secure: process.env.NODE_ENV === "production",
    sameSite: "lax",
    path: "/",
    maxAge: SESSION_TTL_SECONDS,
  });
  redirect("/");
}

export async function logout(): Promise<void> {
  (await cookies()).delete(SESSION_COOKIE);
  redirect("/login");
}
