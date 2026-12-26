import { createHash, timingSafeEqual } from "node:crypto";
import type { Device } from "./schema";

export const hashToken = (token: string): string =>
  createHash("sha256").update(token).digest("hex");

export function parseBearer(header: string | null): string | null {
  const match = header?.match(/^Bearer (\S+)$/);
  return match?.[1] ?? null;
}

export function isValidDeviceToken(device: Device, token: string): boolean {
  const a = Buffer.from(hashToken(token));
  const b = Buffer.from(device.tokenHash);
  return a.length === b.length && timingSafeEqual(a, b);
}
