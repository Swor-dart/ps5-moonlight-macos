<div align="center">

# PS5 Moonlight for Mac

**HDMI streaming to your phone · Super resolution · Frame generation for 30 fps games · Controller input**

[⬇ Download for Mac](https://github.com/Swor-dart/ps5-moonlight-macos/releases/download/v0.1.2/PS5-Moonlight-macOS-arm64.zip) · [First-time setup](#start-here) · [简体中文](README.zh-CN.md)

</div>

If official PS Remote Play drops your session or its 1080p limit leaves you wanting more control over picture quality, this project gives you another route. A capture card brings the PS5’s HDMI picture and sound into your Mac. The Mac can enhance the picture before streaming it to your phone. Pair a controller with the phone and its buttons, sticks and triggers reach the console. Your Windows PC can stay off.

![PS5 HDMI enters the Mac through a capture card, video streams to the phone, and controller input returns via the Mac](assets/setup.svg)

## What changes when you play?

| What you notice | What you can try |
| --- | --- |
| The stream stutters or disconnects | **Moonlight** receives the stream on your phone. Check the Mac preview first. If it stutters too, check capture. If it looks smooth, try 50 Mbps before digging further: upload bandwidth is the usual cause. Play over 5G has been tested. Stability against official Remote Play on the same network has yet to be measured. |
| Map labels or subtitles look soft when enlarged | **Veyra** is the Mac app in the bundle that displays and processes the HDMI picture. Try MetalFX super resolution in its picture settings and compare lettering and edges. Upscaling happens on the Mac. Choose the resolution sent to the phone in Moonlight. |
| Camera pans look uneven in a 30 fps game | On a supported Mac, try **2× frame generation (30→60 fps)**. Veyra creates an intermediate picture between two game frames. The 60→30 deduplication option removes repeats from a 60 Hz HDMI feed. If interpolation consistently misses the display deadline, Veyra returns to passthrough. The game still responds at its original frame rate. Ghosting and input latency need testing per game. |
| Your mobile controller lacks a PS button or touchpad | **Sunshine** sends the picture to your phone and forwards controller input back to the PS5. Hold Menu for about a second to open Control Center. Hold Menu and click the left stick within one second for a touchpad click. |

## Start here

**You’ll need** a PS5, an Apple Silicon Mac running macOS 27.2 or later, a Mac-compatible HDMI video and audio capture card, an iPhone or Android phone, and a compatible controller. Connect the console, Mac and phone to the same home network for setup.

1. **Connect the capture card.** Run HDMI from the PS5 to the card’s HDMI **input**, then connect the card to your Mac over USB. If game capture shows a black screen, turn off Enable HDCP under PS5 Settings → System → HDMI. [Capture setup reference](https://help.elgato.com/hc/en-us/articles/5329003032973-Elgato-Game-Capture-HD60-X-PlayStation-5-Setup)
2. **Get the game on your Mac.** Extract the whole player ZIP into a permanent folder and double-click `开始串流.command` (Start). Grant Veyra camera and microphone access, and Sunshine screen and system audio recording access. Select the card’s video and audio inputs in Veyra and enable audio monitoring. Once you see and hear the game, press ⌘⇧F for fullscreen. Your phone will see that entire display.
3. **Pair the Mac with the console for controls.** On the PS5, enable Remote Play under Settings → System → Remote Play and open Link Device. On the Mac, double-click `配对PS5.command`. Enter the console’s LAN IPv4, your PSN account’s Base64 Account ID and the **eight-digit code** on the TV. Find the console address under PS5 Settings → Network → Connection Status. Skip this step if already paired. [Local tool for finding your Base64 Account ID](https://github.com/chiaki-ng/chiaki-ng/blob/43728af2e639fecb8a7af1cd68c29820a40de973/scripts/psn-account-id.py)
4. **Pair your phone with the Mac.** Install Moonlight and add the Mac’s LAN address. Open `https://localhost:47990` in a browser on the Mac, create a local admin account on first use and approve the **four-digit PIN** shown in Moonlight. [Download for iPhone](https://apps.apple.com/app/id1000551566) · [Download for Android](https://play.google.com/store/apps/details?id=com.limelight)
5. **Play.** Connect the controller to your phone and select **PS5 HDMI** in Moonlight. Next time, just start the Mac host and connect from the phone. Double-click `停止串流.command` (Stop) when finished.

> If you started the host from a Terminal window, run `停止串流.command` before closing that window. macOS tears down processes a terminal launched, which takes Sunshine with it and drops the phone connection.

The apps are ad-hoc signed. If macOS blocks the first launch, verify the download source and use the per-item Open Anyway option in Privacy & Security. Use the bundled Stop and Start commands if a permission change requires a restart.

### Choosing picture quality on your phone

Choose the resolution and video bitrate in Moonlight on your phone, then connect or reconnect. Starting with v0.1.2, the bundled Sunshine configuration removes the 1080p and 12 Mbps caps. For a first session, try 1080p, which has been tested on a phone.

**A player has streamed 4K to a phone with a healthy received frame rate.** Controls felt responsive, with barely perceptible input lag. The stutter reported earlier in complex scenes traced back to insufficient upload bandwidth on the Mac side; at 4K and 50 Mbps it no longer appears. The client used for this test offered no 1440p option, so that resolution remains untested.

If 4K stutters, keep the resolution and frame rate the same and drop the video bitrate to 50 Mbps; the bottleneck is usually upload bandwidth rather than encode or decode. When playing away from home, leave headroom below your home connection’s measured upload speed. Enable the statistics overlay in Moonlight’s settings to compare network frame drops and received frame rate between runs. [Moonlight’s guide to streaming statistics](https://github.com/moonlight-stream/moonlight-docs/wiki/Frequently-Asked-Questions#what-do-the-numbers-mean-in-the-on-screen-connection-statistics)

## Mac desktop and game streaming (optional)

The same Sunshine build can stream games running on the Mac itself, without Veyra, a capture card or a PS5. Double-click **`开始Mac串流.command`** (Start Mac streaming), add and PIN-pair the Mac using [Moonlight PC](https://github.com/moonlight-stream/moonlight-qt/releases/latest) (a portable Windows version is available), select `Mac Desktop`, and launch the game manually. Double-click **`停止Mac串流.command`** (Stop Mac streaming) before closing the launch terminal. Both modes share the same ports and pairing identity, so stop the current mode before starting the other. The wrong mode's start/stop entry refuses to interrupt it.

- Mac mode enables native keyboard and mouse input and disables gamepads and PS5 forwarding. If input does not work, check Sunshine's macOS Accessibility and Screen & System Audio Recording permissions. The host input backend and VideoToolbox encoders have been verified; in-game Windows client input, relative mouse movement and network performance still need real-device testing. Disable Moonlight's remote desktop mouse optimization for games that capture relative motion. The PS5 mode is unchanged.
- Start with 1080p / 60 fps / 15 Mbps and H.264 or HEVC on a LAN, then tune for your connection. No game-specific compatibility or anti-cheat bypass is provided.
- If neither public IPv6 nor inbound public IPv4 is available, install [Tailscale](https://tailscale.com/kb/1017/install) on both endpoints, join the same private network, and add the Mac's Tailscale IP to Moonlight. Tailscale attempts direct connectivity and may fall back to a relay; relay latency and throughput may be unsuitable for gaming. Moonlight does not perform NAT hole punching by itself. Keep the Sunshine management port 47990 private. Desktop mode can control the entire Mac, so retain only trusted Moonlight clients.

The Mac mode uses separate `sunshine-ps5/sunshine-mac.conf` and `apps-mac.json` files without replacing the PS5 configuration, application list or pairing state. No Sunshine rebuild is required.

## Controller buttons

| Controller gesture | PS5 action |
| --- | --- |
| Tap and release Menu | Options |
| Hold Menu for about one second | PS button, opening Control Center |
| Hold Menu, then press the left stick (L3) within one second | Touchpad click |
| Press L3 on its own | The game's usual L3 action |

The backend supports one console, one player and one controller. Touchpad clicks work. Swipes, motion input, rumble and adaptive trigger feedback are unimplemented.

Enable networking and network wake in PS5 rest mode to let the host request a wake-up when a controller connects.

### LAN and internet streaming

**At home**, connect your phone and Mac to the same LAN and add the **Mac’s LAN address** in Moonlight. The Mac also pairs with the PS5 and sends controller input over the LAN. LAN play needs no domain name or incoming WAN rule.

<details>
<summary>Playing away from home with public IPv4, IPv6 and DDNS</summary>

**Away from home, check for public IPv4 first.** If the home router has a public IPv4 address that accepts incoming traffic, start with IPv4. Reserve a LAN IPv4 address for the Mac and forward the ports below to that address, matching each protocol. Turn off Wi-Fi on the phone and manually add the home public IPv4 address in Moonlight. If it changes, ddns-go can update the streaming hostname’s **A record** to the public IPv4 address.

**If there is upstream NAT**, compare the router’s WAN IPv4 with the public IPv4 used by the home connection. A private WAN address, an address in the shared range `100.64.0.0/10`, or a mismatch calls for checking the upstream gateway. If a modem/router you control holds the public IP, forward through both routers. With ISP-controlled NAT (CGNAT), forwarding on the home router alone cannot create an inbound mapping. Ask the ISP for public IPv4 or try IPv6. [Shared address space](https://www.rfc-editor.org/rfc/rfc6598)

**For direct IPv6**, confirm the Mac has a current global IPv6 address and the phone’s mobile network can reach IPv6. Allow inbound streaming traffic to the Mac in the router’s IPv6 firewall and add the Mac’s global IPv6 in Moonlight. For a changing address, use ddns-go to update the hostname’s **AAAA record**. If both paths work, test each address over cellular and choose based on connection stability, latency and frame drops.

| Default inbound ports in this build | Destination |
| --- | --- |
| TCP 47984, 47989, 48010 | Streaming Mac |
| UDP 47998–48000 | Streaming Mac |

Recalculate the ports if you changed Sunshine’s base port. Keep the Sunshine admin UI (47990) and ddns-go admin UI local. ddns-go updates DNS. Moonlight connects directly over TCP and UDP. With Cloudflare, set the streaming hostname to **DNS only (grey cloud)**. Existing websites can keep separate reverse-proxied hostnames. [ddns-go](https://github.com/jeessy2/ddns-go) · [Cloudflare DNS](https://developers.cloudflare.com/dns/proxy-status/) · [Sunshine port mappings](https://github.com/SunshineStream/Sunshine/blob/17f39afe6aa9d48ad3d977e99d6462a20236e592/src/upnp.cpp)

</details>

### Paste this into an AI assistant on your Mac

<details>
<summary>Expand and copy the setup prompt</summary>

> Help me set up https://github.com/Swor-dart/ps5-moonlight-macos so I can open PS5 HDMI in Moonlight on my phone and play with a controller. Read README.md. Check the Mac architecture, macOS version and whether the project folder already contains working copies of build/Veyra.app and sunshine-ps5/Sunshine.app. Prefer the prebuilt macOS arm64 ZIP in Releases. If I choose a source build, use BUILD.md to build the pinned revisions in separate directories, verify both app signatures, bundled libraries and ps5-pair, and run the offline controller test. Preserve existing settings and pairings. When permissions or pairing details are needed, give me one local action at a time. I will enter my account ID and PIN locally. Help me start the host with 开始串流.command and connect on the same LAN. Verify that the phone receives picture and sound and the controller operates the PS5. If I need my Base64 Account ID, guide me through obtaining it locally. If a step fails, tell me exactly where.

> For remote play, verify LAN picture, sound and input first. Check the router’s WAN IPv4, the actual public IPv4 and any upstream NAT. If public IPv4 accepts inbound connections, verify the Mac’s LAN reservation, TCP/UDP forwarding and DNS A record. For IPv6, check cellular IPv6, the Mac’s preferred non-temporary global address, its AAAA record and the firewall destination. For hostnames, check authoritative and public DNS and advertise only working address families. Before changing DNS or firewall settings, show me the destination, protocol and ports for approval. Have me disable Wi-Fi and test by address and hostname. If both routes work, compare stability, latency and frame drops. Recheck DNS and rule destinations after address changes.

</details>

## Development and source

[Build and offline test](BUILD.md) · [Runtime libraries, licenses and corresponding source](BINARY-SOURCES.md)

## Upstream projects and licenses

- **Veyra for macOS** provides the Apple Silicon capture and preview application. It derives from Likely7's Veyra-NRVideo. The pinned port uses GPLv3 and carries notices for its third-party components. [macOS port](https://github.com/FijshH/Veyra-macOS/tree/9be2eac7050977c8ddc12c9ccf98b9b755560b19) · [Original project](https://github.com/Likely7/Veyra-NRVideo) · [Third-party notices](https://github.com/FijshH/Veyra-macOS/blob/9be2eac7050977c8ddc12c9ccf98b9b755560b19/THIRD_PARTY_NOTICES.md) · [License](licenses/Veyra-GPL-3.0.txt)
- **Sunshine** provides the streaming host and encoder integration. The pinned release uses GPLv3. [Pinned source](https://github.com/SunshineStream/Sunshine/tree/17f39afe6aa9d48ad3d977e99d6462a20236e592) · [License](licenses/Sunshine-GPL-3.0.txt)
- **chiaki-ng / libchiaki** provides PS5 registration, wake-up and controller transport under AGPLv3 with an OpenSSL exception. [Pinned source](https://github.com/chiaki-ng/chiaki-ng/tree/43728af2e639fecb8a7af1cd68c29820a40de973) · [License and exception](licenses/libchiaki-AGPL-3.0-only-OpenSSL.txt)
- **Moonlight** provides the iOS and Android clients. [App Store](https://apps.apple.com/app/id1000551566) · [Google Play](https://play.google.com/store/apps/details?id=com.limelight)

## License and development credits

The integration code and documentation contributed here are licensed under GPLv3. The upstream code in the patches retains its original notices. The December 2026 patches adapt Veyra’s preview and frame timing and connect Sunshine’s macOS input path to libchiaki. [Project license](LICENSE)

OpenAI Codex assisted with implementation, testing and preparing the bilingual documentation. Hardware verification was performed by the project maintainer.
