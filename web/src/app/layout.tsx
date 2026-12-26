import type { Metadata, Viewport } from "next";
import "./globals.css";

export const metadata: Metadata = { title: "ESP32 Map", description: "Quản lý màn hình bản đồ ESP32" };
export const viewport: Viewport = { width: "device-width", initialScale: 1, themeColor: "#0f1115" };

export default function RootLayout({ children }: { children: React.ReactNode }) {
  return (
    <html lang="vi">
      <body>
        <main>{children}</main>
      </body>
    </html>
  );
}
