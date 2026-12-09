# POINT CAMERA

**POINT CAMERA** is an open-source, minimalist point-and-shoot camera inspired by bare-PCB, transparent retro cameras. Engineered around the dual-core **ESP32** microcontroller, it features a 24-pin DVP CMOS image sensor, a high-contrast 0.96" OLED live HUD, a high-speed SPI MicroSD card slot, an ergonomic shoulder shutter button, a 4-way tactile D-Pad for real-time retro film filters, and innovative integrated side-wall slider grooves that allow a glass or acrylic viewfinder sheet to slide directly into the PCB!

When the **MODE** button is pressed, the camera cycles between 4 distinct photographic color profiles: **Natural (Normal)**, **Vivid Retro Warm**, **Monochrome B&W**, and **1970s Vintage Sepia**.

---

## Photos & Screenshots

### Front View 
![Front View](images/pcb_3d_front.png)
### Rear View 
![Rear View](images/pcb_3d_rear.png)

---
## How It Works

- **Camera & USB Board:** The ESP32-CAM plugs into the front middle with the lens facing out, and the USB programmer plugs into the back bottom-left corner so flashing code is easy. Running the MicroSD slot in 1-bit mode frees up three pins for the screen and buttons.
- **Buttons:** You get a top Shutter button and a 4-way D-Pad (`UP`, `DOWN`, `MODE`, `STAT`) on the right side. All 5 buttons read through one pin (`GPIO 12`) using a small resistor ladder.
- **Screen & Viewfinder:** A small 0.96" OLED at the bottom-right shows your active filter, photo count, and SD space. Above the camera is a 47 × 38.5 mm cutout for an acrylic viewfinder window.
- **Battery Power:** A 3.7V LiPo battery connects through a power switch to a 5V boost module to run the camera reliably, with two diodes protecting the battery and USB power from colliding.
---

## Bill of Materials (BOM)

| Item | Qty | Supplier | Cost/item | Total Cost | link |
| :--- | :---: | :--- | :---: | :---: | :--- |
| **ESP32 38-Pin Development Board (Dual-Core WiFi/BT)** | 1 | Robu.in | $5.35 | $5.35 | [Robu.in](https://robu.in/product/esp32-38pin-development-board-wifibluetooth-ultra-low-power-consumption-dual-core/) |
| **0.96-inch I2C OLED Display Module (SSD1306 128x64 Blue)** | 1 | Robu.in | $2.15 | $2.15 | [Robu.in](https://robu.in/product/0-96-inch-i2c-oled-display-module-blue/) |
| **Micro SD Card Adapter Module (SPI Interface)** | 1 | Robu.in | $0.75 | $0.75 | [Robu.in](https://robu.in/product/micro-sd-card-module/) |
| **OV2640 2MP Camera Module with 24-Pin FPC Cable** | 1 | Robu.in | $4.85 | $4.85 | [Robu.in](https://robu.in/product/ov2640-camera-module-with-adapter-board/) |
| **SanDisk Ultra 16GB MicroSDHC UHS-I Card (Class 10)** | 1 | Robu.in | $3.90 | $3.90 | [Robu.in](https://robu.in/product/sandisk-ultra-16gb-microsdhc-uhs-i-card/) |
| **6x6x5mm Tactile Push Button Switches (Pack of 10)** | 1 | Robu.in | $0.23 | $0.23 | [Robu.in](https://robu.in/product/6x6x5-tactile-push-button-switch/) |
| **Hirose 24-Pin 0.5mm Pitch Bottom-Contact FPC Connector** | 1 | LCSC | $0.45 | $0.45 | [LCSC](https://www.lcsc.com/product-detail/FFC-FPC-Connectors_Hirose-Electric-FH12-24S-0-5SH-55_C23912.html) |
| **2.54mm 1x40-Pin Female Single Row Header Strips (Pack of 10)** | 1 | Robu.in | $1.43 | $1.43 | [Robu.in](https://robu.in/product/2-54mm-1x40-pin-female-single-row-header-strip-pack-of-10/) |
| **M2.5 Brass Hex Threaded Pillar Standoff Spacers (Pack of 10)** | 1 | Robu.in | $0.95 | $0.95 | [Robu.in](https://robu.in/product/m2-5-brass-hex-threaded-pillar-standoff-spacers-pack-of-10/) |
| **Importing Tax and Customs Duty** | 1 | Customs / Shipping | $35.00 | $35.00 | — |
| **Estimated total shipping** | 1 | — | — | $0.00 | — |
| **Total Project Cost** | **9** | — | — | **$55.06** | — |

---

## How to Build

1. **Solder the Low-Profile Surface Mount FPC Connector**:
   - Align the 24-pin 0.5mm pitch `CAM1` connector onto the SMD pads at the bottom center of the board.
   - Solder using a fine-tip soldering iron or solder paste and hot air.
2. **Solder the Tactile Push Buttons**:
   - Insert and solder the 5× 6×6×5mm tactile buttons: `SW2` (Shutter), `SW3` (UP), `SW4` (DOWN), `SW5` (LEFT), and `SW6` (RIGHT).
3. **Solder the Female Socket Headers**:
   - Solder the 2× 1×18 female socket headers for the ESP32 (`J_ESP_TOP` and `J_ESP_BOT`).
   - Solder the 1×4 female socket header for the OLED display (`DISP1`).
   - Solder the 1×6 female socket header for the MicroSD module (`J4`).
4. **Mount the M2.5 Brass Standoffs**:
   - Fasten the 6× M2.5 brass standoffs through mounting holes `H1` to `H6` to protect the PCB back and give it a firm grip.
5. **Slide in the Viewfinder Sheet**:
   - Slide the clear acrylic or glass sheet ($48.5 \times 32 \times 1.5\text{ mm}$) into the left and right side-wall grooves (`GROOVE-L` and `GROOVE-R`) until it rests on the bottom stop shelves.
6. **Plug In the Modular Breakout Boards**:
   - Insert the ESP32 board into `J_ESP_TOP` and `J_ESP_BOT`.
   - Plug the 0.96" SSD1306 OLED into `DISP1` (glass facing downward).
   - Plug the SPI MicroSD card module into `J4`.
   - Insert the 24-pin FPC camera ribbon into `CAM1` and lock the flip latch.
7. **Connect USB Power & Shoot**:
   - Plug any standard 5V USB power bank into the ESP32 USB port. Aim through the optical viewfinder and press the Shutter button!

---

## Software

The firmware supports physical hardware

### Arduino IDE Upload Instructions
1. Open the Arduino IDE (v2.0 or newer).
2. In **File > Preferences > Additional Boards Manager URLs**, add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. In **Tools > Board > Boards Manager**, install `esp32` by Espressif.
4. In **Sketch > Include Library > Manage Libraries...**, install:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
5. Under **Tools**, configure:
   - **Board**: `ESP32 Dev Module`
   - **Partition Scheme**: `Huge APP (3MB No OTA/1MB SPIFFS)`
   - **CPU Frequency**: `240MHz`
6. Open the firmware sketch: [`esp32_camera_firmware.ino`](esp32_camera_firmware.ino).
7. Select your COM port and hit **Upload**!

---
---

## KiCad & Production Files


- **KiCad PCB Layout**: [diy_camera.kicad_pcb](diy_camera.kicad_pcb)
- **Fabrication Gerber Archive**: [gerbers/](gerbers/)
- **Bill of Materials Spreadsheet**: [BOM.csv](BOM.csv)
- **Bill of Materials Documentation**: [BOM.md](BOM.md)
