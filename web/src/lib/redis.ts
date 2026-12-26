import Redis from "ioredis";
import { getEnv } from "@/lib/env";

export type KeyValueStore = Pick<Redis, "get" | "set" | "del" | "smembers" | "sadd" | "srem" | "ping">;

declare global {
  var __redis: Redis | undefined;
}

/** Reuse one connection across hot reloads and warm serverless invocations. */
export function getRedis(): KeyValueStore {
  globalThis.__redis ??= new Redis(getEnv().REDIS_URL, { maxRetriesPerRequest: 2 });
  return globalThis.__redis;
}
