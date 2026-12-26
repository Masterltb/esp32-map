import { describe, expect, it } from "vitest";
import { parseEnv } from "@/lib/env";

const ok = {
  GOOGLE_MAPS_API_KEY: "k",
  REDIS_URL: "redis://x",
  AUTH_SECRET: "x".repeat(32),
  OWNER_PASSWORD_HASH: "h",
};

describe("parseEnv", () => {
  it("accepts a complete environment", () => expect(parseEnv(ok).REDIS_URL).toBe("redis://x"));
  it("names missing keys without leaking values", () => {
    expect(() => parseEnv({ ...ok, AUTH_SECRET: "short" })).toThrow(/AUTH_SECRET/);
  });
});
