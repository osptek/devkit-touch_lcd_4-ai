# 小智语音助手 · ESP32-S3-Touch-LCD-4-AI

[English](README_EN.md) · [返回开发板首页](../../README.md)

基于 [小智 ESP32](https://github.com/78/xiaozhi-esp32) v1.5.9 的移植工程。原移植版已在 ESP32-TPCB4-AI 上运行。工程保留原板型标识 **SILA-86hezi**，在菜单中显示为 **SILA-86盒子**。

## 编译与烧录

准备 ESP-IDF 5.4.1 和 USB 数据线。首次构建需要联网下载锁定版本的组件。在仓库根目录打开 ESP-IDF 终端，将 COM5 替换为 CH340X 对应的串口。

> **首次上电前**，请断开 D1、D2 上的外部负载。启动时 InitializeRGB() 会将 PCA9557 的 IO2 和 IO3 置高，分别控制这两路输出。接回负载前请先确认输出状态。

```bash
cd examples/xiaozhi-esp32
idf.py set-target esp32s3
idf.py build
idf.py -p COM5 flash monitor
```

首次配置时执行 set-target。后续编译可直接执行 idf.py build，重复设置目标会重建本地配置。按 Ctrl+] 退出串口监视器。

## 配网与激活

1. 没有保存 Wi-Fi 信息时，连接屏幕提示的 Xiaozhi 开头的热点，打开提示的配网页面。
2. 为开发板配置 2.4 GHz Wi-Fi。若设备显示激活码，请按屏幕提示完成激活。
3. 联网后说“你好小智”，观察屏幕状态并检查扬声器回复。在线对话需要可用的服务端，默认使用 MQTT + UDP。

## 板级配置

| 文件 | 内容 |
| --- | --- |
| [默认配置](sdkconfig.defaults.esp32s3) | ESP32-S3、16 MB Flash、八线 PSRAM、中文界面、唤醒与音频处理 |
| [音频引脚](main/boards/SILA-86hezi/config.h) | ES7210、ES8311、I²S 与 I²C |
| [显示引脚](main/boards/SILA-86hezi/lcd_st7701.h) | ST7701、RGB 时序信号、数据线与背光 |
| [主板初始化](main/boards/SILA-86hezi/sila_86_dev_board.cc) | PCA9557、显示、按键和音频 |
| [分区表](partitions.csv) | 语音模型和两个 OTA 应用分区 |

## 来源与许可

保留原作者 Xiaoxia 的 [MIT 许可及版权声明](LICENSE)。组件、字体和图像素材各自适用其原有许可。
