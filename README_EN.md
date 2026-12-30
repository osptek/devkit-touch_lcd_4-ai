<img align="left" alt="OSPTEK" src="./images/logo.png" width="200" />
<br clear="all" />

<h1 align="center">ESP32-S3 Touch LCD 4 · AI</h1>

<p align="center">Dual microphones for voice input and a 4-inch touchscreen for the conversation.</p>

<p align="center">English | <a href="./README.md">简体中文</a></p>

<p align="center"><img alt="ESP32-S3-Touch-LCD-4-AI" src="./images/product.png" width="480" /></p>

<p align="center"><sub>The voice chat screen is an example. The interface depends on the installed firmware.</sub></p>

## Overview

The **ESP32-S3-Touch-LCD-4-AI** combines a 4-inch touchscreen with two microphones for voice and touch control. The **ES7210** captures audio, while the **ES8311** codec and **NS4150B** amplifier handle playback. With firmware for speech recognition and near- or far-field wake-up, the board can serve as a voice assistant or a smart home control panel.

| At a glance | Configuration |
| :--- | :--- |
| **Display** | 4-inch · 480×480 · RGB display with capacitive touch |
| **MCU** | ESP32-S3 · 16 MB Flash · 8 MB PSRAM |
| **Audio** | Dual microphones · ES7210 · ES8311 · NS4150B |
| **Expansion** | I²C · PCA9557 · Two digital outputs |

**Start here**　[Examples](#examples) · [Quick Start](#quick-start) · [Board Layout](#board-layout) · [User Guide and Schematics](./docs/ESP32-S3-Touch-LCD-4-AI_User_Guide_2025-05-07_CN.pdf)

**Explore**　[Specifications](#specifications) · [Display](#display) · [Hardware Resources](#hardware-resources) · [Documentation](#documentation)

---

## Specifications

### MCU & Memory

| Item | Specification |
| ---- | ---- |
| Product | ESP32-S3-Touch-LCD-4-AI |
| Mainboard | ESP32-TPCB4-AI |
| Module | ESP32-S3-WROOM-1U-N16R8 |
| Flash | 16 MB |
| PSRAM | 8 MB |
| Wireless | 2.4 GHz Wi-Fi, Bluetooth LE 5, external antenna connector |

### Audio

| Item | Specification |
| ---- | ---- |
| Input | Dual microphones with ES7210 audio capture |
| Codec | ES8311 |
| Amplifier | NS4150B |
| Speaker connector | MX1.25 |

### Interfaces & Power

| Item | Specification |
| ---- | ---- |
| Programming and debugging | USB Type-C, CH340X USB-to-UART bridge |
| Expansion | I²C header, PCA9557 I/O expander |
| Digital outputs | Two terminals marked D1 and D2 |
| Terminal supply | 12 V DC per page 3 of the user guide |
| Battery management | TP4057 charger and CW2015 fuel gauge |

## Display

The 4-inch capacitive touchscreen connects through **FPC1**. The parallel RGB bus carries the 480×480 image, and I²C carries touch data.

<details>
<summary><strong>View display and touch pin assignments</strong></summary>

| Interface | Signal order | ESP32-S3 GPIO numbers |
| --- | --- | --- |
| I²C | SCL / SDA | 4 / 5 |
| LCD | MOSI / SCLK / CS | 39 / 38 / 45 |
| LCD | PCLK / DE / VSYNC / HSYNC | 48 / 47 / 21 / 14 |
| LCD | LCD_BK | 13 |
| RGB | DB1–DB7 | 0 / 12 / 11 / 10 / 9 / 46 / 3 |
| RGB | DB8–DB11 | 20 / 19 / 8 / 18 |
| RGB | DB13–DB17 | 17 / 16 / 15 / 7 / 6 |

The DB labels follow FPC1 on page 5 of the guide. GPIO0 serves both BOOT and DB1.

</details>

## Hardware Resources

### Board Layout

<p align="center"><a href="./images/board.png"><img alt="ESP32-TPCB4-AI Board layout" src="./images/board.png" width="720" /></a></p>

### Audio and Expansion Pins

| Interface | Signal order | ESP32-S3 GPIO numbers |
| --- | --- | --- |
| I²C | SCL / SDA | 4 / 5 |
| I²S | MCK / BCK / WS | 40 / 41 / 42 |
| I²S | I2S_DO / I2S_DI | 1 / 2 |

The **PCA9557** (U14) uses I²C address `0x19`. IO0 controls the audio supply, IO1 enables the amplifier, and IO2 and IO3 control the two digital outputs.

| PCA9557 | IO0 | IO1 | IO2 | IO3 |
| --- | --- | --- | --- | --- |
| U14 | TLV_EN | PA_EN | MOS_KEY1 | MOS_KEY2 |

## Quick Start

1. Check that the board is marked **ESP32-TPCB4-AI**. Connect the Type-C port to your computer with a USB data cable.
2. Locate the CH340X serial port and select it in your ESP-IDF development environment. The automatic download circuit uses DTR and RTS to control EN and GPIO0.
3. Check the GPIO assignments under [Display](#display) and [Audio and Expansion Pins](#audio-and-expansion-pins) when configuring your application.

> **Terminal power**　Page 3 specifies 12 V DC. The 12–24 V label on page 2 describes the converter. A 24 V input rating for the complete board has not been confirmed.

## Examples

### Xiaozhi Voice Assistant

The [Xiaozhi ESP32 v1.5.9 port](./examples/xiaozhi-esp32/README_EN.md) has run on the **ESP32-TPCB4-AI**. It drives the 480×480 display with the ST7701 and uses two microphones and a speaker for voice conversations. The default UI is Chinese and the wake phrase is “你好小智” (Nǐ hǎo Xiǎozhì).

From the repository root in an **ESP-IDF 5.4.1** terminal, replace COM5 with your serial port. Disconnect external loads from D1 and D2 before the first test.

```bash
cd examples/xiaozhi-esp32
idf.py set-target esp32s3
idf.py build
idf.py -p COM5 flash monitor
```

[Wi-Fi and activation](./examples/xiaozhi-esp32/README_EN.md#wi-fi-and-activation) · [Board configuration](./examples/xiaozhi-esp32/main/boards/SILA-86hezi/config.h) · [MIT license](./examples/xiaozhi-esp32/LICENSE)

## Repository Layout

```text
devkit-touch_lcd_4-ai/
├── README.md
├── README_EN.md
├── docs/          # User guide and schematics
├── images/        # Product photo and board layout
├── examples/
│   └── xiaozhi-esp32/   # Xiaozhi Voice Assistant v1.5.9
└── osptek.yml
```

## Documentation

- [ESP32-S3-Touch-LCD-4-AI User Guide (Chinese PDF)](./docs/ESP32-S3-Touch-LCD-4-AI_User_Guide_2025-05-07_CN.pdf)
- [ESP32-TPCB4-AI Schematics (pages 4–7)](./docs/ESP32-S3-Touch-LCD-4-AI_User_Guide_2025-05-07_CN.pdf#page=4)
- [Board layout (PNG)](./images/board.png)

---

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
