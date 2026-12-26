import RedisMock from "ioredis-mock";
import { beforeEach, describe, expect, it } from "vitest";
import { createDeviceRepository } from "@/features/devices/repository";
import { deviceConfigSchema } from "@/features/devices/schema";

const config = deviceConfigSchema.parse({ schemaVersion: 1, map: { lat: 10, lng: 106, zoom: 12 }, refreshSeconds: 60 });

describe("device repository", () => {
  let repo: ReturnType<typeof createDeviceRepository>;
  beforeEach(async () => {
    const redis = new RedisMock();
    await redis.flushall();
    repo = createDeviceRepository(redis as never);
  });

  it("saves, lists and gets devices", async () => {
    await repo.save({ id: "b", tokenHash: "h", config });
    await repo.save({ id: "a", tokenHash: "h", config });
    expect((await repo.list()).map((d) => d.id)).toEqual(["a", "b"]);
    expect((await repo.get("a"))?.config.map.type).toBe("roadmap");
  });
  it("returns null for unknown and removes devices", async () => {
    expect(await repo.get("nope")).toBeNull();
    await repo.save({ id: "a", tokenHash: "h", config });
    await repo.remove("a");
    expect(await repo.list()).toEqual([]);
  });
});
