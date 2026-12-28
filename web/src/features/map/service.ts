import { createHash } from "node:crypto";
import type { DeviceConfig } from "@/features/devices/schema";
import { toDeviceJpeg } from "./image";
import { buildStaticMapUrl } from "./static-maps-url";

export class UpstreamMapError extends Error {}

export interface MapImage {
  /** null when the caller already holds the picture identified by `etag`. */
  body: Buffer | null;
  etag: string;
}

export interface MapCache {
  get(key: string): Promise<string | null>;
  set(key: string, value: string, mode: "EX", seconds: number): Promise<unknown>;
}

export interface MapServiceDeps {
  apiKey: string;
  cache: MapCache;
  fetchImpl?: typeof fetch;
  cacheSeconds?: number;
}

/** Changes whenever anything that affects the picture changes. */
export function mapEtag(map: DeviceConfig["map"]): string {
  const digest = createHash("sha256").update(JSON.stringify(map)).digest("hex").slice(0, 16);
  return `"${digest}"`;
}

export function createMapService(deps: MapServiceDeps) {
  const { apiKey, cache, fetchImpl = fetch, cacheSeconds = 600 } = deps;

  async function render(map: DeviceConfig["map"]): Promise<Buffer> {
    const res = await fetchImpl(buildStaticMapUrl(map, apiKey));
    if (!res.ok) throw new UpstreamMapError(`Google Static Maps returned ${res.status}`);
    return toDeviceJpeg(Buffer.from(await res.arrayBuffer()));
  }

  return {
    async getImage(map: DeviceConfig["map"], knownEtag?: string | null): Promise<MapImage> {
      const etag = mapEtag(map);
      // Answer before touching cache or Google: an unchanged map must cost nothing.
      if (knownEtag === etag) return { body: null, etag };
      const key = `map:${etag}`;
      const hit = await cache.get(key);
      if (hit) return { body: Buffer.from(hit, "base64"), etag };
      const body = await render(map);
      await cache.set(key, body.toString("base64"), "EX", cacheSeconds);
      return { body, etag };
    },
  };
}
