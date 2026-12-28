import RedisMock from "ioredis-mock";
import sharp from "sharp";
import { beforeEach, describe, expect, it, vi } from "vitest";
import { deviceConfigSchema } from "@/features/devices/schema";
import { toDeviceJpeg } from "@/features/map/image";
import { createMapService, mapEtag, UpstreamMapError } from "@/features/map/service";
import { buildStaticMapUrl } from "@/features/map/static-maps-url";

const { map } = deviceConfigSchema.parse({
  schemaVersion: 1,
  map: { lat: 10.7769, lng: 106.7009, zoom: 14, markers: [{ lat: 10.7, lng: 106.7, label: "a" }] },
});

const noisePng = () =>
  sharp({ create: { width: 640, height: 480, channels: 3, background: "#4a90d9" } }).png().toBuffer();

describe("buildStaticMapUrl", () => {
  it("encodes center, zoom, size, type, markers and key", () => {
    const url = new URL(buildStaticMapUrl(map, "KEY"));
    expect(url.searchParams.get("center")).toBe("10.7769,106.7009");
    expect(url.searchParams.get("size")).toBe("640x480");
    expect(url.searchParams.get("maptype")).toBe("roadmap");
    expect(url.searchParams.get("markers")).toBe("color:red|label:A|10.7,106.7");
    expect(url.searchParams.get("key")).toBe("KEY");
  });
});

describe("toDeviceJpeg", () => {
  it("outputs a 320x240 baseline JPEG within the size budget", async () => {
    const jpeg = await toDeviceJpeg(await noisePng());
    const meta = await sharp(jpeg).metadata();
    expect([meta.format, meta.width, meta.height, meta.isProgressive]).toEqual(["jpeg", 320, 240, false]);
    expect(jpeg.length).toBeLessThanOrEqual(40_000);
  });
});

describe("map service", () => {
  beforeEach(async () => {
    await new RedisMock().flushall();
  });

  const setup = (status = 200) => {
    const fetchImpl = vi.fn(async () => new Response(status === 200 ? new Uint8Array(await noisePng()) : null, { status }));
    return { fetchImpl, service: createMapService({ apiKey: "k", cache: new RedisMock() as never, fetchImpl }) };
  };

  it("caches by config so repeated polls call Google once", async () => {
    const { fetchImpl, service } = setup();
    const first = await service.getImage(map);
    const second = await service.getImage(map);
    expect(fetchImpl).toHaveBeenCalledTimes(1);
    expect(second.body).toEqual(first.body);
    expect(first.etag).toBe(mapEtag(map));
  });
  it("does not call Google when the device already holds this picture", async () => {
    const { fetchImpl, service } = setup();
    const image = await service.getImage(map, mapEtag(map));
    expect(image).toEqual({ body: null, etag: mapEtag(map) });
    expect(fetchImpl).not.toHaveBeenCalled();
  });
  it("renders again when the device holds an older picture", async () => {
    const { fetchImpl, service } = setup();
    const image = await service.getImage(map, mapEtag({ ...map, zoom: 15 }));
    expect(image.body).not.toBeNull();
    expect(fetchImpl).toHaveBeenCalledTimes(1);
  });
  it("changes etag when the map changes", () => {
    expect(mapEtag({ ...map, zoom: 15 })).not.toBe(mapEtag(map));
  });
  it("maps a Google failure to UpstreamMapError", async () => {
    await expect(setup(403).service.getImage(map)).rejects.toBeInstanceOf(UpstreamMapError);
  });
});
