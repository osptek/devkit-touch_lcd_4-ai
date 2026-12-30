<img align="left" alt="OSPTEK" src="./images/logo.png" width="200" />
<br clear="all" />

<h1 align="center">ESP32-S3 Touch LCD 4 · AI</h1>

<p align="center">双麦克风拾音，4 英寸触摸屏同步显示对话。</p>

<p align="center"><a href="./README_EN.md">English</a> | 简体中文</p>

<p align="center"><img alt="ESP32-S3-Touch-LCD-4-AI" src="./images/product.png" width="480" /></p>

<p align="center"><sub>图中为语音对话界面示例，实际界面取决于所用固件。</sub></p>

## 产品概览

**ESP32-S3-Touch-LCD-4-AI** 是一款支持语音和触摸交互的 4 英寸开发板。双麦克风通过 **ES7210** 采集声音，**ES8311** 编解码器和 **NS4150B** 功放负责播放。配合语音识别和近场、远场唤醒固件，可用于智能家居中控、语音助手和触摸控制面板。

| 一眼了解 | 配置 |
| :--- | :--- |
| **显示** | 4 英寸 · 480×480 · RGB 电容触摸屏 |
| **主控** | ESP32-S3 · 16 MB Flash · 8 MB PSRAM |
| **音频** | 双麦克风 · ES7210 · ES8311 · NS4150B |
| **扩展** | I²C · PCA9557 · 两路数字输出 |

**从这里开始**　[示例工程](#示例工程) · [快速开始](#快速开始) · [接口标注](#接口标注) · [使用指南及原理图](./docs/ESP32-S3-Touch-LCD-4-AI_User_Guide_2025-05-07_CN.pdf)

**继续了解**　[规格参数](#规格参数) · [屏幕](#屏幕) · [硬件资源](#硬件资源) · [相关资料](#相关资料)

---

## 规格参数

### 主控与存储

| 项目 | 规格 |
| ---- | ---- |
| 产品型号 | ESP32-S3-Touch-LCD-4-AI |
| 主板 | ESP32-TPCB4-AI |
| 主控模组 | ESP32-S3-WROOM-1U-N16R8 |
| Flash | 16 MB |
| PSRAM | 8 MB |
| 无线 | 2.4 GHz Wi-Fi、Bluetooth LE 5，外接天线接口 |

### 音频

| 项目 | 规格 |
| ---- | ---- |
| 拾音 | 双麦克风，ES7210 音频采集 |
| 编解码 | ES8311 |
| 功放 | NS4150B |
| 扬声器接口 | MX1.25 |

### 接口与供电

| 项目 | 规格 |
| ---- | ---- |
| 下载与调试 | USB Type-C，CH340X USB 转串口 |
| 扩展接口 | I²C，PCA9557 I/O 扩展 |
| 数字输出 | 两路，端子标记为 D1、D2 |
| 端子供电 | 12 V DC，见使用指南第 3 页 |
| 电池管理 | TP4057 充电芯片、CW2015 电量计 |

## 屏幕

4 英寸电容触摸屏通过 **FPC1** 连接主板。RGB 并行总线传输 480×480 画面，触摸信号通过 I²C 传输。

<details>
<summary><strong>查看显示与触摸引脚</strong></summary>

| 接口 | 信号顺序 | ESP32-S3 GPIO 编号 |
| --- | --- | --- |
| I²C | SCL / SDA | 4 / 5 |
| LCD | MOSI / SCLK / CS | 39 / 38 / 45 |
| LCD | PCLK / DE / VSYNC / HSYNC | 48 / 47 / 21 / 14 |
| LCD | LCD_BK | 13 |
| RGB | DB1–DB7 | 0 / 12 / 11 / 10 / 9 / 46 / 3 |
| RGB | DB8–DB11 | 20 / 19 / 8 / 18 |
| RGB | DB13–DB17 | 17 / 16 / 15 / 7 / 6 |

DB 编号沿用原理图第 5 页 FPC1 的网络名。GPIO0 同时连接 BOOT 和 DB1。

</details>

## 硬件资源

### 接口标注

<p align="center"><a href="./images/board.png"><img alt="ESP32-TPCB4-AI 主板接口与器件标注" src="./images/board.png" width="720" /></a></p>

### 音频与扩展引脚

| 接口 | 信号顺序 | ESP32-S3 GPIO 编号 |
| --- | --- | --- |
| I²C | SCL / SDA | 4 / 5 |
| I²S | MCK / BCK / WS | 40 / 41 / 42 |
| I²S | I2S_DO / I2S_DI | 1 / 2 |

**PCA9557**（U14）的 I²C 地址为 `0x19`。IO0 和 IO1 分别控制音频电源和功放，IO2 和 IO3 控制两路数字输出。

| PCA9557 | IO0 | IO1 | IO2 | IO3 |
| --- | --- | --- | --- | --- |
| U14 | TLV_EN | PA_EN | MOS_KEY1 | MOS_KEY2 |

## 快速开始

1. 对照[接口标注](#接口标注)确认主板型号为 **ESP32-TPCB4-AI**。使用支持数据传输的 USB 线将 Type-C 接口连接至电脑。
2. 在电脑上找到 CH340X 对应的串口，在 ESP-IDF 开发环境中选择该端口。自动下载电路通过 DTR 和 RTS 控制 EN 和 GPIO0。
3. 配置应用工程时，对照[屏幕](#屏幕)和[音频与扩展引脚](#音频与扩展引脚)检查 GPIO 分配。

> **端子供电**　指南第 3 页指定 12 V DC。第 2 页的 12–24 V 标注描述降压电路，未确认整板支持 24 V 输入。

## 示例工程

### 小智语音助手

[小智 ESP32 v1.5.9](./examples/xiaozhi-esp32/README.md) 已在 **ESP32-TPCB4-AI** 上跑通。示例使用 ST7701 驱动 480×480 屏幕，配合双麦克风和扬声器进行语音对话。默认启用中文界面和“你好小智”唤醒词。

在 **ESP-IDF 5.4.1** 终端中，从仓库根目录执行以下命令。将 COM5 换成实际串口。首次调试前请断开 D1、D2 的外部负载。

```bash
cd examples/xiaozhi-esp32
idf.py set-target esp32s3
idf.py build
idf.py -p COM5 flash monitor
```

[配网与激活](./examples/xiaozhi-esp32/README.md#配网与激活) · [板级配置](./examples/xiaozhi-esp32/main/boards/SILA-86hezi/config.h) · [MIT 许可证](./examples/xiaozhi-esp32/LICENSE)

## 仓库结构

```text
devkit-touch_lcd_4-ai/
├── README.md
├── README_EN.md
├── docs/          # 使用指南和原理图
├── images/        # 产品图和接口标注
├── examples/
│   └── xiaozhi-esp32/   # 小智语音助手 v1.5.9
└── osptek.yml
```

## 相关资料

- [ESP32-S3-Touch-LCD-4-AI 使用指南（中文 PDF）](./docs/ESP32-S3-Touch-LCD-4-AI_User_Guide_2025-05-07_CN.pdf)
- [ESP32-TPCB4-AI 原理图（第 4～7 页）](./docs/ESP32-S3-Touch-LCD-4-AI_User_Guide_2025-05-07_CN.pdf#page=4)
- [主板接口与器件标注 (PNG)](./images/board.png)

---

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
