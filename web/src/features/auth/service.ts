import bcrypt from "bcryptjs";

export async function verifyOwnerPassword(password: string, hash: string): Promise<boolean> {
  return bcrypt.compare(password, hash);
}
