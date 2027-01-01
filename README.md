# ESP32 IPTV

ESP32 IPTV is a small IPTV player for the **LILYGO T-Embed**. It combines an ESP32-S3 client with a Nuxt 3 server that provides live channel streams.

## How it works

1. The server reads channel sources from `server/channels.json`.
2. The server exposes the configured channels and proxies their streams through FFmpeg and `yt-dlp`.
3. The ESP32 connects to Wi-Fi, requests a configured stream, and plays its audio and video.

## Repository structure

- [`server/`](server/) — Nuxt 3 web interface, channel configuration, and stream API.
- [`client/`](client/) — PlatformIO firmware for the LILYGO T-Embed.
- [`LICENSE`](LICENSE) — MIT license.

## Documentation

- [Server setup and API](server/README.md)
- [Client setup and firmware development](client/README.md)

The server and ESP32 must be connected to the same network. The firmware must use the server machine's LAN address rather than `localhost`.
