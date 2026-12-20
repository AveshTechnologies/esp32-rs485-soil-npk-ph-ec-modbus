# ESP32 Industrial RS485 Soil NPK, pH & EC Monitoring Station (Modbus RTU)

Starter ESP32 Modbus RTU polling firmware and MAX485 half-duplex wiring guide for reading **Nitrogen (N), Phosphorus (P), Potassium (K), Soil pH, Electrical Conductivity (EC), Moisture, and Temperature** from industrial 5-pin RS485 soil probes.

- **Full Hardware Kit & Viva Pack:** https://aveshtech.in/projects/iot-soil-npk-ph-ec-monitoring-station/
- **Kit Options:** Complete DIY Kit (₹11,199) or Fully Assembled & Bench-Tested (+₹899 → ₹12,098)

---

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | ESP32 DevKit v1 | Dual-core Wi-Fi controller (Hardware UART2) |
| 1 | Industrial RS485 7-in-1 Soil Probe | Waterproof stainless prongs (NPK, pH, EC, Temp, Moisture) |
| 1 | MAX485 TTL-to-RS485 Module | Half-duplex transceiver with DE/RE direction control |
| 1 | 1.3" OLED + 18650 Battery Pack + Step-Up Rail | Portable field power (12V probe excitation) |

## MAX485 -> ESP32 Wiring

| MAX485 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| `RO` (Receiver Out) | `GPIO 16` (`RX2`) | UART2 Receive |
| `DI` (Driver In) | `GPIO 17` (`TX2`) | UART2 Transmit |
| `DE` & `RE` (tied together) | `GPIO 4` | `HIGH` = TX, `LOW` = RX |
| `A` / `B` | Probe Yellow (`A`) / Blue (`B`) | Differential RS485 pair |

---

## About Avesh Technologies

Built and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & engineering lab crafting 3D shadow projection lamps, custom 3D printed enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT hardware kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & Robotics Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Demos & Bench Tests:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595
