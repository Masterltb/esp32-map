import type { DeviceConfig } from "@/features/devices/schema";

type MapConfig = DeviceConfig["map"];

export const SOURCE_SIZE = { width: 640, height: 480 } as const;

const markerParam = (m: NonNullable<MapConfig["markers"]>[number]): string => {
  const parts = [`color:${m.color ?? "red"}`];
  if (m.label) parts.push(`label:${m.label.toUpperCase()}`);
  parts.push(`${m.lat},${m.lng}`);
  return parts.join("|");
};

/** Builds a Static Maps URL. 640x480 at scale 1 is downsized 2x to 320x240 for a sharper result. */
export function buildStaticMapUrl(map: MapConfig, apiKey: string): string {
  const url = new URL("https://maps.googleapis.com/maps/api/staticmap");
  url.searchParams.set("center", `${map.lat},${map.lng}`);
  url.searchParams.set("zoom", String(map.zoom));
  url.searchParams.set("size", `${SOURCE_SIZE.width}x${SOURCE_SIZE.height}`);
  url.searchParams.set("maptype", map.type);
  url.searchParams.set("format", "png");
  for (const m of map.markers ?? []) url.searchParams.append("markers", markerParam(m));
  url.searchParams.set("key", apiKey);
  return url.toString();
}
