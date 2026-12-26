import { cookies } from "next/headers";
import { redirect } from "next/navigation";
import { getEnv } from "@/lib/env";
import { SESSION_COOKIE, verifySession } from "@/lib/session";

/** Call at the top of any protected server component or action. */
export async function requireOwner(): Promise<void> {
  const token = (await cookies()).get(SESSION_COOKIE)?.value;
  if (!(await verifySession(getEnv().AUTH_SECRET, token))) redirect("/login");
}
