import { z } from "zod";

/** Mirrors contracts/device-config.schema.json — tests/contracts keeps both in sync. */
export const markerSchema = z.object({
  lat: z.number(),
  lng: z.number(),
  color: z.string().regex(/^[a-z]+$|^0x[0-9A-Fa-f]{6}$/).optional(),
  label: z.string().max(1).optional(),
});

export const deviceConfigSchema = z.object({
  schemaVersion: z.literal(1),
  name: z.string().max(32).optional(),
  map: z.object({
    lat: z.number().min(-85).max(85),
    lng: z.number().min(-180).max(180),
    zoom: z.number().int().min(1).max(20),
    type: z.enum(["roadmap", "satellite", "terrain", "hybrid"]).default("roadmap"),
    markers: z.array(markerSchema).max(10).optional(),
  }).strict(),
  refreshSeconds: z.number().int().min(15).max(3600).default(60),
  brightness: z.number().int().min(0).max(100).default(80),
  etag: z.string().optional(),
}).strict();

export type DeviceConfig = z.infer<typeof deviceConfigSchema>;

export interface Device {
  id: string;
  config: DeviceConfig;
  /** SHA-256 hex of the device token; the token itself is never stored. */
  tokenHash: string;
  lastSeenAt?: number;
}
