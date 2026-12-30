# Xiaozhi Voice Assistant · ESP32-S3-Touch-LCD-4-AI

[简体中文](README.md) · [Back to the board](../../README_EN.md)

This port of [Xiaozhi ESP32](https://github.com/78/xiaozhi-esp32) v1.5.9 has run on the ESP32-TPCB4-AI. It retains the original board ID **SILA-86hezi**, shown as **SILA-86盒子** in menuconfig.

## Build and flash

Use ESP-IDF 5.4.1 and a USB data cable. The first build downloads the locked dependencies. Start in the repository root in an ESP-IDF terminal and replace COM5 with the CH340X serial port.

> **Before power-up**, disconnect external loads from D1 and D2. InitializeRGB() drives PCA9557 IO2 and IO3 high during startup. Check both outputs before reconnecting loads.

```bash
cd examples/xiaozhi-esp32
idf.py set-target esp32s3
idf.py build
idf.py -p COM5 flash monitor
```

Run set-target once for initial setup. Use idf.py build for subsequent builds, since setting the target again resets the local configuration. Press Ctrl+] to leave the serial monitor.

## Wi-Fi and activation

1. If no Wi-Fi credentials are stored, join the Xiaozhi hotspot shown on the screen and open the displayed setup page.
2. Configure a 2.4 GHz Wi-Fi network. If an activation code appears, follow the on-screen instructions.
3. Say “你好小智” (Nǐ hǎo Xiǎozhì) and check the display and speaker response. Online conversation requires an available backend. The default transport is MQTT + UDP.

## Board configuration

| File | Purpose |
| --- | --- |
| [Defaults](sdkconfig.defaults.esp32s3) | ESP32-S3, 16 MB Flash, octal PSRAM, Chinese UI, wake word and audio processing |
| [Audio pins](main/boards/SILA-86hezi/config.h) | ES7210, ES8311, I²S and I²C |
| [Display pins](main/boards/SILA-86hezi/lcd_st7701.h) | ST7701, RGB timing signals, data lines and backlight |
| [Board initialization](main/boards/SILA-86hezi/sila_86_dev_board.cc) | PCA9557, display, button and audio |
| [Partition table](partitions.csv) | Speech model and two OTA application slots |

## Credits and license

The original [MIT license and copyright notice](LICENSE) by Xiaoxia are included. Components, fonts and images retain their respective licenses.
