import { NextResponse } from "next/server";
import { getRedis } from "@/lib/redis";

export const dynamic = "force-dynamic";

export async function GET() {
  try {
    await getRedis().ping();
    return NextResponse.json({ status: "ok" });
  } catch {
    return NextResponse.json(
      { error: { code: "redis_unavailable", message: "Storage is not reachable" } },
      { status: 503 },
    );
  }
}
