import { NextResponse } from "next/server";

/** Error body shape defined in docs/contracts/device-api.md. */
export function apiError(status: number, code: string, message: string): NextResponse {
  return NextResponse.json({ error: { code, message } }, { status });
}
