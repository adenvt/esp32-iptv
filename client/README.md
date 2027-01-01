# ESP32 IPTV Client

PlatformIO firmware for the **LILYGO T-Embed**. The ESP32-S3 connects to Wi-Fi, requests a stream from the server, and plays audio/video on the device.

## Requirements

- LILYGO T-Embed
- PlatformIO Core or the PlatformIO IDE extension
- A Wi-Fi network reachable by both the ESP32 and the IPTV server

## Configuration

Edit [`src/pin_config.h`](src/pin_config.h) before building and set the Wi-Fi credentials and stream endpoint:

```cpp
#define WIFI_SSID     "your-wifi-name"
#define WIFI_PASSWORD "your-wifi-password"
#define SERVER_URL    "http://192.168.1.10:3000/api/stream/0"
```

Use the server machine's LAN address instead of `localhost`, because the ESP32 cannot reach the server through the client device's loopback interface. Keep `LIVESTREAM` enabled when connecting to the server stream endpoint.

Do not commit real Wi-Fi credentials or private stream URLs.

## Build and upload

The firmware uses the `espressif32@9.0.0` platform with the `lilygo-t-display-s3` board alias and the `dev` environment by default. Display output is handled by LovyanGFX for the T-Embed ST7789 panel. From this directory:

```bash
pio run -e dev
pio run -e dev -t upload
```

For an optimized release build:

```bash
pio run -e release
pio run -e release -t upload
```

Open the serial monitor at 115200 baud:

```bash
pio device monitor -b 115200
```

## Source layout

- `src/main.cpp` — Wi-Fi connection and stream loop.
- `src/player.*` — Audio/video playback orchestration.
- `src/audio.*` — Audio playback using ESP_I2S.
- `src/video.*` — JPEG video decoding and display drawing.
- `src/lgfx_config.h` — LovyanGFX T-Embed panel, SPI bus, and backlight configuration.
- `src/pin_config.h` — Hardware pins and local configuration.
