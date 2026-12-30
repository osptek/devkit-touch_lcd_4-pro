<p align="left"><img alt="OSPTEK" src="./images/logo.png" width="200" /></p>

<h1 align="center">ESP32-S3 Touch LCD 4 · Pro</h1>

<p align="center">Touch, audio, and field communication in one panel.</p>

<p align="center">English | <a href="./README.md">简体中文</a></p>

<p align="center"><img alt="OSPTEK ESP32-S3-Touch-4-Pro product banner" src="./docs/images/banner-v2.png" width="100%" /></p>

<p align="center"><sub>Screen UI is a design concept; the running interface depends on the firmware. <a href="./images/product-ui-v2.png">View the product UI preview</a></sub></p>

## Overview

Pro adds an **ES8311 audio codec, NS4150B amplifier**, and microphone/speaker paths to the 3.95-inch 480×480 display and **ESP32-S3-WROOM-1-N16R8**. It also includes RS485, PCA9557 I²C expansion, and optically isolated digital I/O. The hardware corresponds to **ESP32-S3-Touch-Pro V1.1**.

| At a glance | Configuration |
| :--- | :--- |
| **Display** | 3.95 in · 480×480 · ST7701S + FT6336U |
| **Processor** | ESP32-S3 · 16 MB Flash · 8 MB PSRAM |
| **Audio** | ES8311 · NS4150B · MIC / SPEAKER |
| **Expansion** | RS485 · PCA9557 · isolated I/O |

Choose the [hardware demo](./examples/touch_lcd_4-pro/) or the [XiaoZhi voice assistant](./examples/xiaozhi-esp32/README_EN.md). Both are standalone ESP-IDF projects.

**Start here**　[Examples](#examples) · [Hardware Resources](#hardware-resources) · [Documentation](#documentation)

**Explore**　[Specifications](#specifications) · [Display](#display) · [Hardware Resources](#hardware-resources) · [Documentation](#documentation)

---

## Specifications

### MCU & Memory

| Item | Specification |
| ---- | ------------- |
| Product | ESP32-S3-Touch-4-Pro |
| Board / schematic | ESP32-S3-Touch-Pro V1.1 |
| Module | ESP32-S3-WROOM-1-N16R8 |
| Flash | 16 MB |
| PSRAM | 8 MB |
| Wireless | 2.4 GHz Wi-Fi, Bluetooth LE 5 |

### Display & Touch

| Item | Specification |
| ---- | ------------- |
| Panel module | YDP395BT009-V1 (~3.95") |
| Resolution | 480×480 |
| Driver IC | ST7701S |
| Display interface | RGB 18-bit |
| Touch | Capacitive (FT6336U, I²C) |
| Brightness | 350 cd/m² typ. |

Full module details are in [Display](#display) below.

### Audio (Pro)

| Item | Specification |
| ---- | ------------- |
| Codec | ES8311 |
| Amplifier | NS4150B |
| I/O | MIC, SPEAKER |

### Interfaces

| Item | Specification |
| ---- | ------------- |
| USB | Type-C |
| USB-UART | CH340K |
| RS485 | THVD1406DR |
| Sensor / expand | I²C (incl. PCA9557) |
| Isolated I/O | Optocoupler digital I/O |

Pinout and power tree: see the [schematic](./docs/ESP32-S3-Touch-Pro_V1.1.pdf).

## Display

This panel uses OSPTEK TFT module **YDP395BT009-V1**, driver IC **ST7701S**, connected via the LCD FPC; touch is capacitive (I²C, FT6336U).

<details>
<summary><strong>Full display module specifications · YDP395BT009-V1</strong></summary>

| Item | Specification |
| ---- | ------------- |
| Module | YDP395BT009-V1 |
| Size | 3.95" diagonal |
| Display mode | Normally Black |
| Resolution | 480 (H) RGB × 480 (V) |
| Pixel pitch | 153 μm × 153 μm |
| Active area | 71.86 × 70.18 mm |
| Module outline | 83.85 × 83.85 × 3.27 mm |
| Arrangement | RGB vertical stripe |
| Interface | RGB 18-bit (HSYNC / VSYNC / DE / DCLK); init via 3-wire SPI (SDA / SCL / CS) |
| Driver IC | ST7701S |
| Brightness | 350 cd/m² typ. (min. ~300) |
| Viewing angle | All view (~80° typ.) |
| Contrast | ~1000:1 typ. |
| Backlight | 8 white LEDs (~12 V / 40 mA typ.) |
| Operating temp. | −20 ℃ ~ +70 ℃ |
| Storage temp. | −30 ℃ ~ +80 ℃ |

Touch signals `TP_SCL` / `TP_SDA` / `TP_INT` / `TP_RESET` share the same FPC; supply typically 2.8–3.3 V.

</details>

### Display Documents

- [Panel datasheet YDP395BT009-V1 (PDF)](./docs/YDP395BT009-V1.pdf)
- [Assembly CAD (YDP395BT009-V1)](./docs/YDP395BT009-V1.dwg)
- [Driver IC ST7701S datasheet (PDF)](./docs/ST7701S_SPEC_V1.3.pdf)
- [Touch IC FT6336U datasheet (PDF)](./docs/FT6336U_DataSheet_V1.1.pdf)
- [Init sequence (text)](./docs/BOE3.95_480x480_ST7701S_init.txt)

## Hardware Resources

### Appearance

<p align="center">
  <img alt="ESP32-S3-Touch-4-Pro front" src="./images/product-front.png" width="320" />
  &nbsp;&nbsp;
  <img alt="ESP32-S3-Touch-4-Pro back" src="./images/product-back.png" width="320" />
</p>

### Onboard Resources

| Resource | Notes |
| -------- | ----- |
| ESP32-S3-WROOM-1-N16R8 | Wi-Fi + BLE MCU module |
| CH340K | USB-UART |
| THVD1406DR | RS485 transceiver |
| PCA9557 | I²C I/O expander |
| ES8311 + NS4150B | Audio codec / amp |
| Optocouplers | Isolated digital I/O |
| USB Type-C | Power / flash |
| Terminal block | External power and bus |

### Board Layout

<p align="center"><img alt="ESP32-S3-Touch-4-Pro board layout" src="./images/board-layout.png" width="720" /></p>

For a fuller write-up, see the [product manual](./docs/ESP32-S3-Touch-Pro%204%E5%AF%B8WiFi%E4%B8%B2%E5%8F%A3%E5%B1%8F20260604.pdf).

### Schematic

<p align="center"><img alt="ESP32-S3-Touch-4-Pro schematic overview" src="./images/schematic-overview.jpg" width="720" /></p>

Full PDF:

- [ESP32-S3-Touch-Pro V1.1 schematic (PDF)](./docs/ESP32-S3-Touch-Pro_V1.1.pdf)

## Examples

Pro-only demo: RGB ST7701 (480×480) + FT6336U touch, RS485 Modbus, PCA9557, and an ES8311 / NS4150B onboard-audio self-test. The project is configured for ESP-IDF 6.1.

| Description | Path |
| ----------- | ---- |
| Touch-4 Pro demo (LVGL 9 · RS485 · onboard audio) | [`examples/touch_lcd_4-pro/`](./examples/touch_lcd_4-pro/) |
| XiaoZhi voice assistant (wake word, touch and animated face) | [Setup and flashing](./examples/xiaozhi-esp32/README_EN.md) |

The commands below build the hardware demo. For voice setup, see the [XiaoZhi guide](./examples/xiaozhi-esp32/README_EN.md).

```bash
cd examples/touch_lcd_4-pro
idf.py set-target esp32s3
idf.py build
idf.py -p <PORT> flash monitor
```

Component dependencies are managed by `main/idf_component.yml` and are fetched on the first build.

## Repository layout

```text
devkit-touch_lcd_4-pro/
├── README.md
├── README_EN.md
├── images/
├── docs/          # datasheets, schematic, shared 86-type enclosure CAD
└── examples/
```

## Documentation

- [Product manual (PDF)](./docs/ESP32-S3-Touch-Pro%204%E5%AF%B8WiFi%E4%B8%B2%E5%8F%A3%E5%B1%8F20260604.pdf)
- [ESP32-S3-Touch-Pro V1.1 schematic (PDF)](./docs/ESP32-S3-Touch-Pro_V1.1.pdf)
- [Panel datasheet YDP395BT009-V1 (PDF)](./docs/YDP395BT009-V1.pdf)
- [Assembly CAD (YDP395BT009-V1)](./docs/YDP395BT009-V1.dwg)
- [Driver IC ST7701S datasheet (PDF)](./docs/ST7701S_SPEC_V1.3.pdf)
- [Touch IC FT6336U datasheet (PDF)](./docs/FT6336U_DataSheet_V1.1.pdf)
- [Init sequence (text)](./docs/BOE3.95_480x480_ST7701S_init.txt)
- [Examples](#examples)
- [ESP32-S3-Touch-4-Classic](../ESP32-S3-Touch-4-Classic/)

### Shared enclosure CAD

The 86-type enclosure (2-layer / 4-layer) is shared by every SKU. Files live in the repo-root `docs/` folder.

- [4-layer: `0302(1).dwg`](./docs/86-enclosure-4-layer/0302(1).dwg)
- [4-layer: `WSD4寸-2d-1116.dwg`](./docs/86-enclosure-4-layer/WSD4%E5%AF%B8-2d-1116.dwg)
- [2-layer: `3.95-01 PCB.dwg`](./docs/86-enclosure-2-layer/3.95-01%20PCB.dwg)
- [2-layer: `增加开口结构外壳20250102.dwg`](./docs/86-enclosure-2-layer/%E5%A2%9E%E5%8A%A0%E5%BC%80%E5%8F%A3%E7%BB%93%E6%9E%84%E5%A4%96%E5%A3%B320250102.dwg)
- [2-layer: `装配0718(1).DWG`](./docs/86-enclosure-2-layer/%E8%A3%85%E9%85%8D0718(1).DWG)

## Where to Buy

<p align="center">
  <a href="https://www.aliexpress.com/store/1105701619"><img alt="AliExpress Official Store" src="https://img.shields.io/badge/AliExpress-Official_Store-E62E04?style=for-the-badge&logo=aliexpress&logoColor=white" /></a>
  &nbsp;&nbsp;
  <a href="https://shop110742373.taobao.com/"><img alt="Taobao Official Store" src="https://img.shields.io/badge/Taobao-Official_Store-FF6A00?style=for-the-badge" /></a>
</p>

**International (AliExpress)**

- Store: [OSPTEK Official Store](https://www.aliexpress.com/store/1105701619)

**China (Taobao)**

- Store: [鱼鹰光电工厂店](https://shop110742373.taobao.com/)

---

## Support

- Technical support / product inquiry: <luyu@osptek.com>
- QQ technical group: **985881096**
- Website: <https://osptek.com/>
- Feel free to open an Issue in this repository if you have any questions

---

<p align="center"><sub>© 2026 OSPTEK · Materials in this repository are licensed under CC BY 4.0</sub></p>
