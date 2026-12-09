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

1. **Resistors & Diodes (Front):** Solder the 6 resistors (`R1`–`R6`) and the two `1N5819` diodes (`D1`, `D2`, matching the cathode band to `K`) on the front side, then trim the leads flush.
2. **Buttons & OLED Header (Rear):** Solder the 5 tactile switches (`SW2`–`SW6`) and the 4-pin female OLED header (`DISP1`) on the back side.
3. **ESP32-CAM & USB Headers:** Solder the two 1×8 female headers for the ESP32-CAM on the front (`J_CAM_TOP`, `J_CAM_BOT`) and the two 1×8 male headers for the ESP32-CAM-MB on the back bottom-left (`J_MB_L`, `J_MB_R`).
4. **Power Parts:** Set the MT3608 boost module to ~5.3V first, then solder it to the front (`OUT+`/`OUT-` left, `VIN+`/`VIN-` right). Solder the slide switch (`SW1`) and battery connector (`J_BATT`) on the back.
5. **Standoffs & Modules:** Attach the M2.5 brass standoffs (`H1`–`H6`). Plug in the ESP32-CAM (lens facing out), OLED screen, MicroSD card (into the ESP32-CAM slot), ESP32-CAM-MB (optional after flashing), and 3.7V LiPo battery.
6. **Final Check:** Inspect all solder joints, confirm battery `+`/`-` polarity and module orientation, and check for shorts with a multimeter.
7. **Power On & Test:** Flip the power switch `ON` and verify the OLED, shutter/D-Pad buttons, camera capture, and SD card saving all work.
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
