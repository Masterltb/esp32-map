import sharp from "sharp";

export const DEVICE_IMAGE = { width: 320, height: 240, maxBytes: 40_000 } as const;
const QUALITY_STEPS = [78, 65, 50, 38] as const;

/**
 * Converts any source image to a baseline (non-progressive) JPEG the ESP32 can decode,
 * lowering quality until it fits the size budget.
 */
export async function toDeviceJpeg(source: Buffer): Promise<Buffer> {
  const resized = await sharp(source)
    .resize(DEVICE_IMAGE.width, DEVICE_IMAGE.height, { fit: "cover" })
    .toBuffer();
  let out = resized;
  for (const quality of QUALITY_STEPS) {
    out = await sharp(resized).jpeg({ quality, progressive: false, chromaSubsampling: "4:2:0" }).toBuffer();
    if (out.length <= DEVICE_IMAGE.maxBytes) break;
  }
  return out;
}
