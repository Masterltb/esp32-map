import { z } from "zod";

const envSchema = z.object({
  GOOGLE_MAPS_API_KEY: z.string().min(1),
  REDIS_URL: z.string().min(1),
  AUTH_SECRET: z.string().min(32, "AUTH_SECRET must be at least 32 characters"),
  OWNER_PASSWORD_HASH: z.string().min(1),
});

export type Env = z.infer<typeof envSchema>;

/** Parse an env-like object. Pure: easy to test. */
export function parseEnv(source: Record<string, string | undefined>): Env {
  const result = envSchema.safeParse(source);
  if (!result.success) {
    const keys = result.error.issues.map((i) => i.path.join(".")).join(", ");
    throw new Error(`Invalid environment variables: ${keys}`);
  }
  return result.data;
}

let cached: Env | undefined;

/** The only place the app reads process.env. Lazy so `next build` needs no secrets at import time. */
export function getEnv(): Env {
  cached ??= parseEnv(process.env);
  return cached;
}
