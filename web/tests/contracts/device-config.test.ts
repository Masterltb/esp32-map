import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import Ajv2020 from "ajv/dist/2020";
import { describe, expect, it } from "vitest";
import { deviceConfigSchema } from "@/features/devices/schema";

const root = resolve(__dirname, "../../../contracts");
const load = (p: string) => JSON.parse(readFileSync(resolve(root, p), "utf8"));
const validate = new Ajv2020({ strict: false, useDefaults: false }).compile(load("device-config.schema.json"));

const fixtures = [
  { file: "fixtures/device-config.valid.json", valid: true },
  { file: "fixtures/device-config.invalid-zoom.json", valid: false },
];

describe("DeviceConfig contract", () => {
  it.each(fixtures)("JSON Schema and zod agree on $file", ({ file, valid }) => {
    const data = load(file);
    expect(validate(data)).toBe(valid);
    expect(deviceConfigSchema.safeParse(data).success).toBe(valid);
  });
});
