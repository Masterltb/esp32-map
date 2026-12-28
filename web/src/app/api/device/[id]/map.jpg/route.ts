import { NextResponse } from "next/server";
import { isValidDeviceToken, parseBearer } from "@/features/devices/device-auth";
import { createDeviceRepository } from "@/features/devices/repository";
import { createMapService, UpstreamMapError } from "@/features/map/service";
import { apiError } from "@/lib/api-error";
import { getEnv } from "@/lib/env";
import { getRedis } from "@/lib/redis";

export const dynamic = "force-dynamic";

export async function GET(req: Request, ctx: { params: Promise<{ id: string }> }) {
  const { id } = await ctx.params;
  const redis = getRedis();
  const device = await createDeviceRepository(redis).get(id);
  const token = parseBearer(req.headers.get("authorization"));
  if (!token) return apiError(401, "unauthorized", "Missing device token");
  // Same answer for unknown device and wrong token: do not reveal which ids exist.
  if (!device || !isValidDeviceToken(device, token)) {
    return apiError(401, "unauthorized", "Invalid device token");
  }

  try {
    const image = await createMapService({ apiKey: getEnv().GOOGLE_MAPS_API_KEY, cache: redis }).getImage(
      device.config.map,
      req.headers.get("if-none-match"),
    );
    const headers = { ETag: image.etag, "Cache-Control": "private, no-cache" };
    if (!image.body) {
      return new NextResponse(null, { status: 304, headers });
    }
    return new NextResponse(new Uint8Array(image.body), {
      headers: { ...headers, "Content-Type": "image/jpeg", "Content-Length": String(image.body.length) },
    });
  } catch (err) {
    if (err instanceof UpstreamMapError) return apiError(502, "map_upstream_error", "Map provider failed");
    throw err;
  }
}
