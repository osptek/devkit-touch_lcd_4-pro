# XiaoZhi voice assistant for OSPTEK Touch LCD 4 Pro

[简体中文](README.md)

For ESP32-S3-Touch-Pro V1.1 (N16R8). The [board port](main/boards/osptek-4-pro/) adds an ES8311 microphone and speaker path, touch input and an animated 480×480 face to a [fixed XiaoZhi revision](https://github.com/78/xiaozhi-esp32/tree/c5d85bdd18ce835fa4e41147c4e57e9e396ceea4). The firmware uses Chinese by default. The application sources are included under the [upstream MIT license](LICENSE). Components retain their own licenses.

## Build and flash

From this directory in an ESP-IDF 6.1.1 terminal with Python 3.12 or newer, run the following commands. The first build needs access to the Espressif component registry.

```bash
idf.py build
idf.py -p COM5 flash monitor
```

Replace COM5 with the CH340K port. Back up any data you need before flashing the application and partition table. Use a full flash to include the font and wake model. Press Ctrl+] to exit the monitor.

The project targets ESP32-S3 and enables Ninja response files on Windows. Use a short checkout path when possible.

## First conversation

Connect the microphone and speaker. Follow the display prompts to set up 2.4 GHz Wi-Fi. Register the device at [xiaozhi.me](https://xiaozhi.me/) if an activation code appears. Online conversations send voice data to the configured service.

Tap the face or say “你好小智”. Green eyes indicate listening. Ask a question and check the subtitles and speaker response. Purple eyes indicate speech playback. If audio is missing, run the [board audio self-test](../touch_lcd_4-pro/) first.

Tap + or − on the right edge to change playback volume in 5% steps. The default is 70%. The device remembers the last setting, including 0% for mute.
