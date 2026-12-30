# 小智语音助手 · OSPTEK Touch LCD 4 Pro

适用 ESP32-S3-Touch-Pro V1.1（N16R8）。使用[小智官方源码快照](https://github.com/78/xiaozhi-esp32/tree/c5d85bdd18ce835fa4e41147c4e57e9e396ceea4)，保留官方配网、激活和语音服务。板级代码在 [osptek-4-pro](main/boards/osptek-4-pro/) 中。本目录包含小智 2.8.0 的应用源码和板级适配，默认目标为 ESP32-S3。

[English](README_EN.md) · [返回开发板首页](../../README.md)

## 编译与烧录

在 ESP-IDF 6.1.1 终端进入本目录。建议使用 Python 3.12 或更新版本。首次构建需联网下载 dependencies.lock 锁定的乐鑫组件。

```bash
idf.py build
idf.py -p COM5 flash monitor
```

将 COM5 换成板载 CH340K 的串口。烧录会替换当前应用和分区表，请先保存需要的数据。首次烧录使用完整的 flash 命令，包含字体和唤醒模型。退出监视器按 Ctrl+]。

Windows 下建议将仓库放在较短的路径中。工程已启用 Ninja 参数文件，以避免编译命令过长。

## 首次对话

1. 接好麦克风和扬声器，上电后按屏幕提示连接配网热点，选择 2.4 GHz Wi-Fi。
2. 如出现激活码，在[小智控制台](https://xiaozhi.me/)添加设备。在线对话会把语音发送给配置的服务端。
3. 说“你好小智”或轻触人脸，等眼睛变成绿色后问“今天是星期几？”。检查识别字幕、语音回复以及第二轮对话。回复时眼睛变紫，嘴部动画随播放状态变化。
4. 如无声音，先用[综合示例](../touch_lcd_4-pro/)做录音回放自检。仅触摸失效时检查串口有无 `Touch unavailable`。如触摸能对话但语音不能唤醒，确认烧录了 assets 分区。

屏幕右侧上方的 + 增大音量，下方的 − 减小音量，每次调整 5%，范围为 0% 到 100%，0% 静音。首次默认 70%，重启保留上次设置。

## 板级实现

- [panel.c](main/boards/osptek-4-pro/panel.c) 沿用综合示例的 ST7701S 初始化表和 RGB 时序，480×480 双帧缓冲。PCA9557 P6 控制背光、P7 控制片选。
- [board.cc](main/boards/osptek-4-pro/board.cc) 使用 FT6336U 触摸触发对话。ES8311 录放均为 16 kHz，MCLK/BCLK/LRCK 为 GPIO40/41/42，主控发送和接收分别为 GPIO2/1，P5 控制功放。
- 仅演示对话和显示，未加入 RS485 或外部 I/O 控制。官方代码和资源保留各自许可，见 [LICENSE](LICENSE) 和各组件声明。
