# Host PS5 streaming on macOS with Sunshine and Moonlight

English · [简体中文](README.zh-CN.md)

Use an always-on Mac as the host to play PS5 on an iPhone or Android phone while your Windows PC stays off. An HDMI capture card brings the console’s picture and sound into the Mac. To make the game playable from the phone, the custom Sunshine backend forwards button presses and stick movements from the phone’s paired controller to the PS5 over the LAN.

```text
Video and audio   PS5 → HDMI capture card → Veyra fullscreen preview → Sunshine → Moonlight
Controller input  Bluetooth controller → phone / Moonlight → Sunshine → libchiaki → PS5
```

## Start here

Install Moonlight on your phone. Use the App Store for iPhone or Google Play for Android. [App Store](https://apps.apple.com/app/id1000551566) · [Google Play](https://play.google.com/store/apps/details?id=com.limelight)

For Apple Silicon running macOS 27.2 or later, download the prebuilt host. [Download the Mac player ZIP](https://github.com/Swor-dart/ps5-moonlight-macos/releases/download/v0.1.1/PS5-Moonlight-macOS-arm64.zip)

1. Extract the entire ZIP, move the folder to its permanent location and double-click `开始串流.command` (Start). Grant Sunshine screen and system audio recording access and Veyra camera and microphone access. Use the included stop and start commands if a permission change requires a restart.
2. For a new console pairing, double-click `配对PS5.command` (Pair PS5). Enter the console’s LAN IPv4 address, your PSN account ID (eight little-endian bytes in Base64) and the eight-digit code under Settings → System → Remote Play → Link Device. Existing pairings can be reused.
3. Select the capture card’s video and audio sources in Veyra and press ⌘⇧F. In Moonlight on the same LAN, add the Mac. On first use, open `https://localhost:47990` on the Mac, create the local admin account and approve the phone’s four-digit PIN. Pair the controller with the phone and open `PS5 HDMI`.
4. Double-click `停止串流.command` (Stop) when finished. The apps are ad-hoc signed. If macOS blocks the first launch, verify the download source and use the system’s per-item Open Anyway option in Privacy & Security.

### Paste this into an AI assistant on your Mac

> Help me set up https://github.com/Swor-dart/ps5-moonlight-macos so I can open PS5 HDMI in Moonlight on my phone and play with a controller. Read README.md and BUILD.md. Check the Mac architecture, build tools and whether the project folder already contains working copies of build/Veyra.app and sunshine-ps5/Sunshine.app. Prefer the prebuilt macOS arm64 ZIP in Releases. If I choose a source build, build the pinned revisions in separate directories, verify both app signatures, bundled libraries and ps5-pair, and run the offline controller test. Preserve existing settings and pairings. When permissions or pairing details are needed, give me one local action at a time. I will enter my account ID and PIN locally. Help me start the host with 开始串流.command and connect on the same LAN. Verify that the phone receives picture and sound and the controller operates the PS5. If a step fails, tell me exactly where.

## What the integration adds

Veyra previews the capture feed and optionally processes the image. Sunshine encodes the display and streams it with system audio. This project supplies Veyra patches for fullscreen preview, Simplified Chinese and frame timing, plus a single-controller PS5 backend for Sunshine, a pairing tool and macOS launch scripts. The backend opens a control-only libchiaki session. It can request a wake-up when the console reports that it is in rest mode.

| Controller gesture | PS5 action |
| --- | --- |
| Tap and release Menu | Options |
| Hold Menu for about one second | PS button, opening Control Center |
| Hold Menu, then press the left stick (L3) within one second | Touchpad click |
| Press L3 on its own | The game's usual L3 action |

The backend supports one console, one player and one controller. Touchpad clicks work. Swipes, motion input, rumble and adaptive trigger feedback are unimplemented.

[Runtime libraries, licenses and corresponding source](BINARY-SOURCES.md)

## Building from source

To develop or modify the patches, build the pinned revisions. [Build notes and offline test](BUILD.md)

## Image quality

There is room to improve upscaling and frame generation in Veyra for macOS when previewing games.

## Upstream projects and licenses

- **Veyra for macOS** provides the Apple Silicon capture and preview application. It derives from Likely7's Veyra-NRVideo. The pinned port uses GPLv3 and carries notices for its third-party components. [macOS port](https://github.com/FijshH/Veyra-macOS/tree/9be2eac7050977c8ddc12c9ccf98b9b755560b19) · [Original project](https://github.com/Likely7/Veyra-NRVideo) · [Third-party notices](https://github.com/FijshH/Veyra-macOS/blob/9be2eac7050977c8ddc12c9ccf98b9b755560b19/THIRD_PARTY_NOTICES.md) · [License](licenses/Veyra-GPL-3.0.txt)
- **Sunshine** provides the streaming host and encoder integration. The pinned release uses GPLv3. [Pinned source](https://github.com/SunshineStream/Sunshine/tree/17f39afe6aa9d48ad3d977e99d6462a20236e592) · [License](licenses/Sunshine-GPL-3.0.txt)
- **chiaki-ng / libchiaki** provides PS5 registration, wake-up and controller transport under AGPLv3 with an OpenSSL exception. [Pinned source](https://github.com/chiaki-ng/chiaki-ng/tree/43728af2e639fecb8a7af1cd68c29820a40de973) · [License and exception](licenses/libchiaki-AGPL-3.0-only-OpenSSL.txt)
- **Moonlight** provides the iOS and Android clients. [App Store](https://apps.apple.com/app/id1000551566) · [Google Play](https://play.google.com/store/apps/details?id=com.limelight)

## License and development credits

The integration code and documentation contributed here are licensed under GPLv3. The upstream code in the patches retains its original notices. The December 2026 patches adapt Veyra’s preview and frame timing and connect Sunshine’s macOS input path to libchiaki. [Project license](LICENSE)

OpenAI Codex assisted with implementation, testing and preparing the bilingual documentation. Hardware verification was performed by the project maintainer.
