import { describe, expect, it } from "vitest";
import { SESSION_TTL_SECONDS, signSession, verifySession } from "@/lib/session";

const secret = "s".repeat(32);

describe("session", () => {
  it("round-trips a signed token", async () => {
    expect(await verifySession(secret, await signSession(secret))).toBe(true);
  });
  it("rejects wrong secret, garbage and missing tokens", async () => {
    const token = await signSession(secret);
    expect(await verifySession("o".repeat(32), token)).toBe(false);
    expect(await verifySession(secret, "garbage")).toBe(false);
    expect(await verifySession(secret, undefined)).toBe(false);
  });
  it("rejects an expired token", async () => {
    const old = await signSession(secret, Date.now() - (SESSION_TTL_SECONDS + 60) * 1000);
    expect(await verifySession(secret, old)).toBe(false);
  });
});
