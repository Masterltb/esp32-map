import { logout } from "@/features/auth/actions";
import { requireOwner } from "@/features/auth/guard";
import { createDeviceRepository } from "@/features/devices/repository";
import { getRedis } from "@/lib/redis";

export const dynamic = "force-dynamic";

export default async function HomePage() {
  await requireOwner();
  const devices = await createDeviceRepository(getRedis()).list();
  return (
    <>
      <h1>Thiết bị</h1>
      {devices.length === 0 && <p className="muted">Chưa có thiết bị nào. Ghép cặp sẽ có ở M4.</p>}
      {devices.map((d) => (
        <div className="card" key={d.id}>
          <strong>{d.config.name ?? d.id}</strong>
          <div className="muted">
            {d.config.map.lat.toFixed(4)}, {d.config.map.lng.toFixed(4)} · zoom {d.config.map.zoom}
          </div>
        </div>
      ))}
      <form action={logout}><button className="link" type="submit">Đăng xuất</button></form>
    </>
  );
}
