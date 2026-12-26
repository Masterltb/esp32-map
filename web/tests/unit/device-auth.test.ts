import { describe, expect, it } from "vitest";
import { hashToken, isValidDeviceToken, parseBearer } from "@/features/devices/device-auth";
import { deviceConfigSchema } from "@/features/devices/schema";

const device = {
  id: "d1",
  tokenHash: hashToken("secret-token"),
  config: deviceConfigSchema.parse({ schemaVersion: 1, map: { lat: 1, lng: 1, zoom: 1 } }),
};

describe("device auth", () => {
  it("accepts the right token and rejects others", () => {
    expect(isValidDeviceToken(device, "secret-token")).toBe(true);
    expect(isValidDeviceToken(device, "other")).toBe(false);
  });
  it("parses Bearer headers strictly", () => {
    expect(parseBearer("Bearer abc")).toBe("abc");
    expect(parseBearer("Basic abc")).toBeNull();
    expect(parseBearer(null)).toBeNull();
  });
});
