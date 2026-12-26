import type { KeyValueStore } from "@/lib/redis";
import { type Device, deviceConfigSchema } from "./schema";

const INDEX_KEY = "devices";
const deviceKey = (id: string) => `device:${id}`;

export function createDeviceRepository(store: KeyValueStore) {
  return {
    async save(device: Device): Promise<void> {
      await store.set(deviceKey(device.id), JSON.stringify(device));
      await store.sadd(INDEX_KEY, device.id);
    },

    async get(id: string): Promise<Device | null> {
      const raw = await store.get(deviceKey(id));
      if (!raw) return null;
      const stored = JSON.parse(raw) as Device;
      return { ...stored, config: deviceConfigSchema.parse(stored.config) };
    },

    async list(): Promise<Device[]> {
      const ids = (await store.smembers(INDEX_KEY)).sort();
      const devices = await Promise.all(ids.map((id) => this.get(id)));
      return devices.filter((d): d is Device => d !== null);
    },

    async remove(id: string): Promise<void> {
      await store.del(deviceKey(id));
      await store.srem(INDEX_KEY, id);
    },
  };
}

export type DeviceRepository = ReturnType<typeof createDeviceRepository>;
