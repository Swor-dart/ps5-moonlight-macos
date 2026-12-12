# Host PS5 streaming on macOS with Sunshine and Moonlight

English · [简体中文](README.zh-CN.md)

Use an always-on Mac as the host to play PS5 on an iPhone while your Windows PC stays off. An HDMI capture card brings the console’s picture and sound into the Mac. To make the game playable from the phone, the custom Sunshine backend forwards button presses and stick movements from the iPhone’s paired controller to the PS5 over the LAN.

```text
Video and audio   PS5 → HDMI capture card → Veyra fullscreen preview → Sunshine → Moonlight
Controller input  Bluetooth controller → iPhone / Moonlight → Sunshine → libchiaki → PS5
```

## What the integration adds

Veyra previews the capture feed and optionally processes the image. Sunshine encodes the display and streams it with system audio. This project supplies Veyra patches for fullscreen preview, Simplified Chinese and frame timing, plus a single-controller PS5 backend for Sunshine, a pairing tool and macOS launch scripts. The backend opens a control-only libchiaki session. It can request a wake-up when the console reports that it is in rest mode.

| Controller gesture | PS5 action |
| --- | --- |
| Tap and release Menu | Options |
| Hold Menu for about one second | PS button, opening Control Center |
| Hold Menu, then press the left stick (L3) within one second | Touchpad click |
| Press L3 on its own | The game's usual L3 action |

The backend supports one console, one player and one controller. Touchpad clicks work. Swipes, motion input, rumble and adaptive trigger feedback are unimplemented.

## Getting started

This is a source-and-patches distribution. You need a macOS-compatible HDMI video and audio capture card, an Apple Silicon Mac, a PS5 with Remote Play enabled, and an iPhone running Moonlight with a compatible controller. Build the two apps from the pinned revisions first. [Build notes and offline test](BUILD.md)

1. Grant camera and microphone access to Veyra and screen and system audio recording access to Sunshine.
2. Pair the PS5 locally in Terminal using the built `ps5-pair` tool. Run `./scripts/start-ps5-stream.command`, add the Mac in Moonlight and approve the client pairing in Sunshine's local web interface.
3. Select the capture card's video and audio sources in Veyra. Press ⌘⇧F on the display Sunshine captures. Other windows and notifications on that display are visible in the stream.
4. Connect the controller to the iPhone and open `PS5 HDMI` in Moonlight. Run `./停止串流.command` to stop. If you already use Sunshine, check that your active app list contains this entry. The launcher installs the sample only when the list is missing.

## Image quality

There is room to improve upscaling and frame generation in Veyra for macOS when previewing games.

## Upstream projects and licenses

- **Veyra for macOS** provides the Apple Silicon capture and preview application. It derives from Likely7's Veyra-NRVideo. The pinned port uses GPLv3 and carries notices for its third-party components. [macOS port](https://github.com/FijshH/Veyra-macOS/tree/9be2eac7050977c8ddc12c9ccf98b9b755560b19) · [Original project](https://github.com/Likely7/Veyra-NRVideo) · [Third-party notices](https://github.com/FijshH/Veyra-macOS/blob/9be2eac7050977c8ddc12c9ccf98b9b755560b19/THIRD_PARTY_NOTICES.md) · [License](licenses/Veyra-GPL-3.0.txt)
- **Sunshine** provides the streaming host and encoder integration. The pinned release uses GPLv3. [Pinned source](https://github.com/SunshineStream/Sunshine/tree/17f39afe6aa9d48ad3d977e99d6462a20236e592) · [License](licenses/Sunshine-GPL-3.0.txt)
- **chiaki-ng / libchiaki** provides PS5 registration, wake-up and controller transport under AGPLv3 with an OpenSSL exception. [Pinned source](https://github.com/chiaki-ng/chiaki-ng/tree/43728af2e639fecb8a7af1cd68c29820a40de973) · [License and exception](licenses/libchiaki-AGPL-3.0-only-OpenSSL.txt)
- **Moonlight for iOS** is the client, installed separately. [Client project](https://github.com/moonlight-stream/moonlight-ios)

## License and development credits

The integration code and documentation contributed here are licensed under GPLv3. The upstream code in the patches retains its original notices. The December 2026 patches adapt Veyra’s preview and frame timing and connect Sunshine’s macOS input path to libchiaki. [Project license](LICENSE)

OpenAI Codex assisted with implementation, testing and preparing the bilingual documentation. Hardware verification was performed by the project maintainer.
