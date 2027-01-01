# ESP32 IPTV — Agent Instructions

## Project Overview

This repository contains two independent applications:

- `server/` — Nuxt 3 server and web interface. It reads channel definitions from `server/channels.json`, serves channel names at `/api/stream`, and proxies channel streams at `/api/stream/<channel>` using FFmpeg and `yt-dlp`.
- `client/` — PlatformIO firmware for the LILYGO T-Embed. It connects to Wi-Fi, requests the configured stream URL, and plays audio/video on the ESP32-S3.

Read `README.md` for the project overview. Read `server/README.md` for server setup and API details, and `client/README.md` for firmware setup and PlatformIO workflows.

## Code Style Guidelines

- Follow the existing formatting and naming conventions in each application.
- Use descriptive variable names.
- Extract complex conditions into meaningful boolean variables.
- Keep server changes within `server/` and firmware changes within `client/` unless a root-level change is required.
- Do not commit Wi-Fi credentials or private stream URLs. Local hardware settings belong in `client/src/pin_config.h`.

## Server Development

Run commands from `server/`:

```bash
corepack enable
yarn install
yarn dev
yarn lint
yarn build
yarn preview
```

The server requires FFmpeg and `yt-dlp`. Use Yarn 4.3.1 through the package manager declaration in `server/package.json`.

When adding or changing channels, update `server/channels.json`. Each channel has a `name`, source `url`, and optional FFmpeg `options` array.

## Firmware Development

Run commands from `client/`:

```bash
pio run -e dev
pio run -e dev -t upload
pio device monitor -b 115200
pio run -e release
pio run -e release -t upload
```

The firmware uses the `espressif32@9.0.0` platform with the `lilygo-t-display-s3` board alias and uses the `dev` environment by default. Configure Wi-Fi credentials and the server LAN URL in `client/src/pin_config.h`. The ESP32 cannot reach a server through `localhost`; use the host machine's LAN address.

## Validation

Before finishing server changes, run:

```bash
cd server
yarn lint
yarn build
```

Before finishing firmware changes, run the relevant PlatformIO build, preferably both `dev` and `release` when the change affects shared code.

## Architecture Notes

- The server's stream endpoints are in `server/server/api/stream/`.
- Server-side stream and media processing helpers are in `server/server/utils/` and `server/utils/`.
- Firmware playback is coordinated by `client/src/player.*`, with JPEG decoding in `client/src/video.*` and audio playback in `client/src/audio.*`.
- The T-Embed display is driven through LovyanGFX; its ST7789 panel, SPI2 bus, and backlight settings are in `client/src/lgfx_config.h`.
- Audio output uses the Arduino `ESP_I2S` (`I2SClass`) API in `client/src/audio.*`.
- `LIVESTREAM` is enabled in `client/src/pin_config.h`; it selects chunked stream handling for the live server endpoint.

## Common Workflows

1. Start the server from `server/` with `yarn dev`.
2. Confirm a channel with `GET /api/stream` or open the web interface at `http://localhost:3000`.
3. Point `SERVER_URL` in `client/src/pin_config.h` to a channel endpoint using the server machine's LAN IP.
4. Build and upload the firmware from `client/` with PlatformIO.
5. Monitor device output at 115200 baud.
