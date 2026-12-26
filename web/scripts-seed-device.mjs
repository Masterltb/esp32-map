// Dev-only until pairing (M4). Usage: REDIS_URL=... npm run seed-device -- <deviceId> [lat] [lng] [zoom]
// Prints the device token ONCE; only its SHA-256 hash is stored.
import { createHash, randomBytes } from "node:crypto";
import Redis from "ioredis";

const [id, lat = "10.7769", lng = "106.7009", zoom = "14"] = process.argv.slice(2);
if (!id || !process.env.REDIS_URL) {
  console.error("Usage: REDIS_URL=... npm run seed-device -- <deviceId> [lat] [lng] [zoom]");
  process.exit(1);
}
const token = randomBytes(24).toString("hex");
const device = {
  id,
  tokenHash: createHash("sha256").update(token).digest("hex"),
  config: {
    schemaVersion: 1,
    map: { lat: Number(lat), lng: Number(lng), zoom: Number(zoom), type: "roadmap" },
    refreshSeconds: 60,
    brightness: 80,
  },
};
const redis = new Redis(process.env.REDIS_URL);
await redis.set(`device:${id}`, JSON.stringify(device));
await redis.sadd("devices", id);
await redis.quit();
console.log(`device ${id} created\ntoken: ${token}`);
