<p align="left"><img alt="OSPTEK" src="./images/logo.png" width="200" /></p>

<h1 align="center">ESP32-S3 Touch LCD 4 · Pro</h1>

<p align="center">触摸、音频与现场通信，集中在一块面板上。</p>

<p align="center"><a href="./README_EN.md">English</a> | 简体中文</p>

<p align="center"><img alt="OSPTEK ESP32-S3-Touch-4-Pro 产品宣传图" src="./docs/images/banner-v2.png" width="100%" /></p>

<p align="center"><sub>屏幕界面为视觉设计示意，实际运行界面取决于所烧录的固件。 <a href="./images/product-ui-v2.png">查看产品界面预览</a></sub></p>

## 产品概览

Pro 版在 3.95 英寸 480×480 触摸屏和 **ESP32-S3-WROOM-1-N16R8** 基础上，加入 **ES8311 音频编解码器、NS4150B 功放**、麦克风与喇叭通路。板载 RS485、PCA9557 I²C 扩展及光耦隔离数字 I/O，适合需要声音交互的控制面板。硬件版本对应 **ESP32-S3-Touch-Pro V1.1**。

| 一眼了解 | 配置 |
| :--- | :--- |
| **显示** | 3.95 英寸 · 480×480 · ST7701S + FT6336U |
| **主控** | ESP32-S3 · 16 MB Flash · 8 MB PSRAM |
| **音频** | ES8311 · NS4150B · MIC / SPEAKER |
| **扩展** | RS485 · PCA9557 · 光耦隔离 I/O |

仓库提供两个独立的 ESP-IDF 示例，可直接运行[综合测试](./examples/touch_lcd_4-pro/)或体验[小智语音助手](./examples/xiaozhi-esp32/)。

**从这里开始**　[示例工程](#示例工程) · [硬件资源](#硬件资源) · [相关资料](#相关资料)

**继续了解**　[规格参数](#规格参数) · [屏幕](#屏幕) · [硬件资源](#硬件资源) · [相关资料](#相关资料)

---

## 规格参数

### 主控与存储

| 项目 | 规格 |
| ---- | ---- |
| 产品型号 | ESP32-S3-Touch-4-Pro |
| 主板 / 原理图 | ESP32-S3-Touch-Pro V1.1 |
| 主控模组 | ESP32-S3-WROOM-1-N16R8 |
| Flash | 16 MB |
| PSRAM | 8 MB |
| 无线 | 2.4 GHz Wi-Fi、Bluetooth LE 5 |

### 显示与触摸

| 项目 | 规格 |
| ---- | ---- |
| 屏模组 | YDP395BT009-V1（约 3.95 英寸） |
| 分辨率 | 480×480 |
| 驱动 IC | ST7701S |
| 显示接口 | RGB 18-bit |
| 触摸 | 电容触摸（FT6336U，I²C） |
| 亮度 | 典型 350 cd/m² |

完整模组参数见下方 [屏幕](#屏幕)。

### 音频（Pro）

| 项目 | 规格 |
| ---- | ---- |
| 编解码 | ES8311 |
| 功放 | NS4150B |
| 输入 / 输出 | MIC、SPEAKER |

### 接口

| 项目 | 规格 |
| ---- | ---- |
| USB | Type-C |
| USB 转串口 | CH340K |
| RS485 | THVD1406DR |
| 传感器 / 扩展 | I²C（含 PCA9557） |
| 隔离 I/O | 光耦数字输入 / 输出 |

引脚与电源树见 [原理图](./docs/ESP32-S3-Touch-Pro_V1.1.pdf)。

## 屏幕

本面板搭载 OSPTEK 自产 TFT 模组 **YDP395BT009-V1**，驱动 IC 为 **ST7701S**，通过主板 LCD FPC 连接；触摸为电容方案（I²C，FT6336U）。

<details>
<summary><strong>查看完整屏幕模组参数 · YDP395BT009-V1</strong></summary>

| 项目 | 规格 |
| ---- | ---- |
| 模组型号 | YDP395BT009-V1 |
| 尺寸 | 3.95 英寸（对角线） |
| 显示模式 | Normally Black |
| 分辨率 | 480（H）RGB × 480（V） |
| 点距 | 153 μm × 153 μm |
| 有效显示区 | 71.86 × 70.18 mm |
| 模组外形 | 83.85 × 83.85 × 3.27 mm |
| 排列 | RGB 垂直条纹 |
| 接口 | RGB 18-bit（含 HSYNC / VSYNC / DE / DCLK）；驱动初始化为 3-wire SPI（SDA / SCL / CS） |
| 驱动 IC | ST7701S |
| 亮度 | 典型 350 cd/m²（最小约 300） |
| 视角 | 全视角（典型约 80°） |
| 对比度 | 典型约 1000:1 |
| 背光 | 8 颗白光 LED（背光供电典型约 12 V / 40 mA） |
| 工作温度 | −20 ℃ ~ +70 ℃ |
| 存储温度 | −30 ℃ ~ +80 ℃ |

触摸侧经同一 FPC 引出 `TP_SCL` / `TP_SDA` / `TP_INT` / `TP_RESET` 等信号，供电典型 2.8–3.3 V。

</details>

### 屏幕相关资料

- [屏模组规格书 YDP395BT009-V1（PDF）](./docs/YDP395BT009-V1.pdf)
- [总成图 CAD（YDP395BT009-V1）](./docs/YDP395BT009-V1.dwg)
- [驱动 IC ST7701S Datasheet（PDF）](./docs/ST7701S_SPEC_V1.3.pdf)
- [触摸 IC FT6336U Datasheet（PDF）](./docs/FT6336U_DataSheet_V1.1.pdf)
- [初始化序列（文本）](./docs/BOE3.95_480x480_ST7701S_init.txt)

## 硬件资源

### 外观

<p align="center">
  <img alt="ESP32-S3-Touch-4-Pro 正面" src="./images/product-front.png" width="320" />
  &nbsp;&nbsp;
  <img alt="ESP32-S3-Touch-4-Pro 背面" src="./images/product-back.png" width="320" />
</p>

### 板载资源概览

| 资源 | 说明 |
| ---- | ---- |
| ESP32-S3-WROOM-1-N16R8 | Wi-Fi + BLE MCU 模组 |
| CH340K | USB 转串口 |
| THVD1406DR | RS485 收发 |
| PCA9557 | I²C I/O 扩展 |
| ES8311 + NS4150B | 音频编解码 / 功放 |
| 光耦 | 隔离数字输入 / 输出 |
| USB Type-C | 供电 / 烧录 |
| 接线端子 | 外部电源与总线接口 |

### 接口标注

<p align="center"><img alt="ESP32-S3-Touch-4-Pro 主板接口与器件标注" src="./images/board-layout.png" width="720" /></p>

更完整的文字说明见[产品说明书](./docs/ESP32-S3-Touch-Pro%204%E5%AF%B8WiFi%E4%B8%B2%E5%8F%A3%E5%B1%8F20260604.pdf)。

### 原理图

<p align="center"><img alt="ESP32-S3-Touch-4-Pro 原理图预览" src="./images/schematic-overview.jpg" width="720" /></p>

完整 PDF：

- [ESP32-S3-Touch-Pro V1.1 原理图（PDF）](./docs/ESP32-S3-Touch-Pro_V1.1.pdf)

## 示例工程

本型号专用演示：RGB ST7701（480×480）+ FT6336U 触摸、RS485 Modbus、PCA9557，以及 ES8311 / NS4150B 板载音频自检。工程按 ESP-IDF 6.1 配置。

| 说明 | 路径 |
| ---- | ---- |
| Touch-4 Pro 演示（LVGL 9 · RS485 · 板载音频） | [`examples/touch_lcd_4-pro/`](./examples/touch_lcd_4-pro/) |
| 小智语音助手（语音唤醒 · 触摸对话 · 480×480 动态表情） | [小智示例与烧录说明](./examples/xiaozhi-esp32/) |

以下命令用于综合测试。小智的编译、配网和激活步骤见[小智说明](./examples/xiaozhi-esp32/README.md)。

```bash
cd examples/touch_lcd_4-pro
idf.py set-target esp32s3
idf.py build
idf.py -p <串口> flash monitor
```

组件依赖由 `main/idf_component.yml` 管理，首次编译会自动拉取。

## 仓库结构

```text
devkit-touch_lcd_4-pro/
├── README.md
├── README_EN.md
├── images/
├── docs/          # 规格书、原理图、86 型外壳 CAD
└── examples/
```

## 相关资料

- [产品说明书（PDF）](./docs/ESP32-S3-Touch-Pro%204%E5%AF%B8WiFi%E4%B8%B2%E5%8F%A3%E5%B1%8F20260604.pdf)
- [ESP32-S3-Touch-Pro V1.1 原理图（PDF）](./docs/ESP32-S3-Touch-Pro_V1.1.pdf)
- [屏模组规格书 YDP395BT009-V1（PDF）](./docs/YDP395BT009-V1.pdf)
- [总成图 CAD（YDP395BT009-V1）](./docs/YDP395BT009-V1.dwg)
- [驱动 IC ST7701S Datasheet（PDF）](./docs/ST7701S_SPEC_V1.3.pdf)
- [触摸 IC FT6336U Datasheet（PDF）](./docs/FT6336U_DataSheet_V1.1.pdf)
- [初始化序列（文本）](./docs/BOE3.95_480x480_ST7701S_init.txt)
- [示例工程](#示例工程)
- [ESP32-S3-Touch-4-Classic](../ESP32-S3-Touch-4-Classic/)

### 系列通用外壳 CAD

86 型外壳（2 层 / 4 层）全型号通用，文件在本仓库 `docs/`。

- [4 层：`0302(1).dwg`](./docs/86-enclosure-4-layer/0302(1).dwg)
- [4 层：`WSD4寸-2d-1116.dwg`](./docs/86-enclosure-4-layer/WSD4%E5%AF%B8-2d-1116.dwg)
- [2 层：`3.95-01 PCB.dwg`](./docs/86-enclosure-2-layer/3.95-01%20PCB.dwg)
- [2 层：`增加开口结构外壳20250102.dwg`](./docs/86-enclosure-2-layer/%E5%A2%9E%E5%8A%A0%E5%BC%80%E5%8F%A3%E7%BB%93%E6%9E%84%E5%A4%96%E5%A3%B320250102.dwg)
- [2 层：`装配0718(1).DWG`](./docs/86-enclosure-2-layer/%E8%A3%85%E9%85%8D0718(1).DWG)

### 芯片资料（乐鑫官方）

- [ESP32-S3 系列产品页（中文）](https://www.espressif.com/zh-hans/products/socs/esp32-s3)
- [ESP-IDF 编程指南 · ESP32-S3（中文）](https://docs.espressif.com/projects/esp-idf/zh_CN/latest/esp32s3/index.html)

## 购买链接

<p align="center">
  <a href="https://shop110742373.taobao.com/"><img alt="淘宝官方店铺" src="https://img.shields.io/badge/淘宝-官方店铺-FF6A00?style=for-the-badge" /></a>
  &nbsp;&nbsp;
  <a href="https://www.aliexpress.com/store/1105701619"><img alt="速卖通官方店铺" src="https://img.shields.io/badge/速卖通-官方店铺-E62E04?style=for-the-badge&logo=aliexpress&logoColor=white" /></a>
</p>

**国内（淘宝）**

- 店铺：[鱼鹰光电工厂店](https://shop110742373.taobao.com/)

**海外（AliExpress）**

- 店铺：[OSPTEK Official Store](https://www.aliexpress.com/store/1105701619)

---

## 技术支持

- 技术支持 / 产品咨询：<luyu@osptek.com>
- QQ 技术交流群：**985881096**
- 公司官网：<https://osptek.com/>
- 有任何问题，都可以在本仓库 Issues 中提问

---

<p align="center"><sub>© 2026 OSPTEK 鱼鹰光电 · 本仓库资料采用 CC BY 4.0 许可</sub></p>
