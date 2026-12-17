<div align="center">

# PS5 Moonlight for Mac

**HDMI 串流到手机 · 超分辨率 · 30 帧游戏补帧 · 蓝牙手柄回传**

[⬇ 下载 Mac 免编译包](https://github.com/Swor-dart/ps5-moonlight-macos/releases/download/v0.1.2/PS5-Moonlight-macOS-arm64.zip) · [第一次使用](#玩家从这里开始) · [English](README.md)

</div>

如果你用官方 PS Remote Play 玩到一半会掉线，或受限于 1080p、想自己调校画质，这套工具给你另一条路。用采集卡把 PS5 的 HDMI 画面和声音送进 Mac，Mac 可以先处理画面，再把它传到手机。手柄用蓝牙连手机，按键、摇杆和扳机会传回 PS5。Windows PC 可以关机。

![PS5 通过 HDMI 采集卡连接 Mac，Mac 串流给手机，手柄输入经 Mac 返回 PS5](assets/setup.svg)

## 玩起来有什么不同？

| 你想改善什么 | 可以怎么用 |
| --- | --- |
| 串流时卡顿、掉线 | 手机用 **Moonlight** 收看。遇到卡顿时，先看 Mac 上的游戏画面：本地也卡就查采集，本地流畅再查串流和网络；确认画面正常后，把码率降到 50 Mbps 试（多数是上行带宽不够）。已有 5G 游玩的真机记录，和官方客户端在同一网络下的稳定性对比仍待测。 |
| 字幕、地图上的小字放大后发糊 | **Veyra** 是包里负责显示和处理游戏画面的 Mac 应用。在「画面」里可试用 MetalFX 超分辨率，比较开关前后的文字和边缘。超分发生在 Mac 端；手机接收的分辨率另在 Moonlight 中选择。 |
| 30 帧游戏转动镜头时不够连贯 | 支持的 Mac 可以尝试 **两倍补帧（30→60 fps）**：在相邻的两张游戏画面之间生成一张过渡画面。启用「60→30 重复帧剔除」，可先去掉 60 Hz HDMI 信号中重复的画面。插帧持续赶不上显示刷新时，Veyra 会自动回到直通。游戏本身仍以原帧率响应输入；拖影和延迟还需按游戏实测。 |
| 手机手柄缺少 PS 键或触摸板 | 包里的 **Sunshine** 负责向手机发送画面，也把手机手柄的操作转给 PS5。按住菜单键约一秒打开控制中心；先按住菜单键，再于一秒内按下左摇杆，就能点击触摸板。 |

## 玩家从这里开始

**准备好**一台 PS5、一台 Apple Silicon Mac（macOS 27.2 或以上）、一张 Mac 可用的 HDMI 音视频采集卡、一部 iPhone 或 Android 手机，以及能连手机的手柄。第一次设置时，把 Mac、PS5 和手机接入同一个家庭网络。

1. **接线。** PS5 的 HDMI 输出接采集卡的 HDMI **输入**，采集卡用 USB 接 Mac。若采集游戏时黑屏，在 PS5「设置 → 系统 → HDMI」里关闭「启用 HDCP」。[采集卡接线说明](https://help.elgato.com/hc/en-us/articles/5329003032973-Elgato-Game-Capture-HD60-X-PlayStation-5-Setup)
2. **让 Mac 显示游戏。** 完整解压玩家包，把文件夹放到固定位置，双击 `开始串流.command`。按提示给 Veyra 相机和麦克风权限，给 Sunshine 屏幕与系统音频录制权限。在 Veyra 选采集卡的视频和音频，开启声音监听；看到游戏并听到声音后，按 ⌘⇧F 全屏。手机会看到这整块屏幕。
3. **让 Mac 能操作 PS5。** 在 PS5「设置 → 系统 → 远程游玩」启用远程游玩，打开「关联设备」。在 Mac 双击 `配对PS5.command`，按提示输入主机的局域网 IPv4、PSN 账号的 Base64 Account ID 和电视上的**八位码**。主机地址可在 PS5「设置 → 网络 → 连接状态」查看。已有配对可跳过。[首次获取 Base64 Account ID 的本机工具](https://github.com/chiaki-ng/chiaki-ng/blob/43728af2e639fecb8a7af1cd68c29820a40de973/scripts/psn-account-id.py)
4. **让手机连上 Mac。** 安装 Moonlight，添加 Mac 的局域网地址。在 Mac 浏览器打开 `https://localhost:47990`，首次使用按提示创建本机管理账号，再批准 Moonlight 显示的**四位 PIN**。[iPhone 下载](https://apps.apple.com/app/id1000551566) · [Android 下载](https://play.google.com/store/apps/details?id=com.limelight)
5. **开始玩。** 手柄连手机，在 Moonlight 点 **PS5 HDMI**。下次只需在 Mac 双击开始入口，再用手机连接。用完双击 `停止串流.command`。

> 从终端窗口启动后，**先双击 `停止串流.command` 再关闭终端窗口**。macOS 退出终端时会连带结束它启动的进程，跳过停止可能让 Sunshine 一起消失，手机随即连不上。

玩家包采用本地临时签名。若 macOS 拦截首次打开，核对下载来源后可在「隐私与安全性」里对该项目选「仍要打开」。更改录制权限后，如需重启，可使用包里的停止和开始入口。

### 手机画质怎么选？

在手机 Moonlight 里选好分辨率和视频码率，再连接或重新连接。v0.1.2 起，随包的 Sunshine 已取消 1080p 和 12 Mbps 上限。第一次玩可以从 1080p 开始，这一档已在手机上实测。

**4K 已在手机上出画，实收帧率正常。** 实测 4K 时手机端串流统计没有异常帧率，操作延迟几乎感觉不到。此前报告的复杂画面卡顿，经复测归因于 Mac 端上传带宽不足；改为 4K + 50 Mbps 后不再出现。这次使用的客户端没有显示 1440p 选项，该档仍待验证。

如果 4K 卡顿，先保持分辨率和帧率，把视频码率降到 50 Mbps 再试——瓶颈通常在上行带宽，而不是编码或解码。外网游玩时，要给家里宽带的实测上传速度留出余量。打开 Moonlight 设置里的串流统计，比较两次的网络丢帧和实际帧率。[Moonlight 串流统计说明](https://github.com/moonlight-stream/moonlight-docs/wiki/Frequently-Asked-Questions#what-do-the-numbers-mean-in-the-on-screen-connection-statistics)

## Mac 桌面与游戏串流（可选）

同一份 Sunshine 也可以串流 Mac 上运行的游戏，无需 Veyra、采集卡或 PS5。双击 **`开始Mac串流.command`**，在 [Moonlight PC](https://github.com/moonlight-stream/moonlight-qt/releases/latest)（Windows 有免安装版）中添加 Mac、完成 PIN 配对，选择 `Mac Desktop` 后手动打开游戏。使用完双击 **`停止Mac串流.command`**，再关闭启动终端。与原 PS5 模式共用一个服务端口和配对身份，两种模式互斥；先停止正在运行的模式再启动另一种。错误的启停入口不会停止另一模式。

- Mac 模式打开原生键鼠、关闭手柄与 PS5 转发；若鼠标或键盘无响应，检查 Sunshine 的「辅助功能」和「屏幕与系统音频录制」授权。键鼠后端与 VideoToolbox 编码已在 Mac 主机验证；Windows 客户端游戏内实际输入、鼠标视角及网络体验尚待实测。玩需要鼠标相对移动的游戏时关闭 Moonlight 的远程桌面鼠标优化。原 PS5 模式不变。
- 推荐先在局域网用 1080p / 60 fps / 15 Mbps 和 H.264 或 HEVC 测试，再按带宽调整。Mac 桌面模式没有游戏专用反作弊兼容性保证，不包含游戏或任何绕过机制。
- 外网没有可用公网 IPv6 或入站 IPv4 时，可在两端自行安装 [Tailscale](https://tailscale.com/kb/1017/install)，在同一私有网络内使用 Mac 的 Tailscale IP 添加主机。Tailscale 尝试直接连接，必要时走中继；中继未必适合游戏。Moonlight 本身不做 NAT 打洞。不要公开 Sunshine 管理端口 47990。桌面模式可控制整台 Mac，请仅保留自己信任的 Moonlight 配对设备。

Mac 模式独立使用 `sunshine-ps5/sunshine-mac.conf` 和 `apps-mac.json`，不覆盖 PS5 配置、应用清单或配对档案。不需要从源码重新编译 Sunshine。

## 手柄按键

| 手柄操作 | PS5 动作 |
| --- | --- |
| 短按菜单键，随后松开 | Options |
| 按住菜单键约一秒 | PS 键，打开控制中心 |
| 先按住菜单键，一秒内按下左摇杆（L3） | 点击触摸板 |
| 单按 L3 | 保留游戏原有的 L3 动作 |

支持一台主机、一名玩家和一个手柄。触摸板支持点击。滑动、陀螺仪、震动和自适应扳机反馈尚未接入。

开启 PS5 的待机联网与网络唤醒后，手机接入手柄时可请求唤醒处于待机的主机。

### 局域网与外网串流

**在家玩**　让手机和 Mac 接入同一局域网，在 Moonlight 里添加 **Mac 的局域网 IP**。PS5 与 Mac 之间的配对和手柄回传也走局域网。在家使用无需设置域名或路由器公网入站规则。

<details>
<summary>外出游玩：公网 IPv4、IPv6 与域名设置</summary>

**外出玩，先看家里的公网 IPv4。** 如果家用路由器有可从外网入站的公网 IPv4，建议先走 IPv4。在路由器上给 Mac 预留固定的局域网 IPv4，把下表的端口按协议转发到这台 Mac。手机关闭 Wi-Fi，在 Moonlight 中手动添加家里的公网 IPv4。若公网地址会变，可让 ddns-go 更新串流域名的 **A 记录**，以后在手机上填域名即可。

**遇到上级路由或运营商 NAT 时**，先比较路由器的 WAN IPv4 和家宽实际出口 IPv4。WAN 是私网地址、落在运营商共享地址段 `100.64.0.0/10`，或两者不一致时，检查上一级光猫或路由器。若公网 IPv4 在自家光猫，可在两级设备完成转发；若公网入口由运营商控制（CGNAT），单改家用路由器不能建立入站映射，可向运营商申请公网 IPv4，或使用下方 IPv6 路线。[共享地址段说明](https://www.rfc-editor.org/rfc/rfc6598)

**公网 IPv6 可直连时**，确认 Mac 有当前有效的全局 IPv6，外出的手机网络也能访问 IPv6。在路由器的 IPv6 防火墙中放行到这台 Mac，手机添加 Mac 的公网 IPv6；动态地址用 ddns-go 更新域名的 **AAAA 记录**。两条路线都通时，分别用地址在移动网络实测，选连接稳定、延迟和丢帧较低的一条。

| 本版本默认入站端口 | 目标 |
| --- | --- |
| TCP 47984、47989、48010 | 串流 Mac |
| UDP 47998–48000 | 串流 Mac |

调整过 Sunshine 基准端口时按实际配置换算。Sunshine 管理端 47990 和 ddns-go 管理端仅留本机。ddns-go 负责更新 DNS，串流的 TCP 和 UDP 由手机直连家庭网络。使用 Cloudflare 时，串流主机名选 **仅 DNS（灰云）**；已有网站可继续使用单独的反代域名。[ddns-go](https://github.com/jeessy2/ddns-go) · [Cloudflare DNS](https://developers.cloudflare.com/dns/proxy-status/) · [Sunshine port mappings](https://github.com/SunshineStream/Sunshine/blob/17f39afe6aa9d48ad3d977e99d6462a20236e592/src/upnp.cpp)

</details>

### 可以直接复制给 Mac 上的 AI 助手

<details>
<summary>展开并复制给 AI 助手</summary>

> 请帮我在这台 Mac 上配置 https://github.com/Swor-dart/ps5-moonlight-macos ，目标是在手机 Moonlight 里打开 PS5 HDMI 并用手柄玩。先看 README.zh-CN.md，检查 Mac 芯片、系统版本，以及项目目录有没有可用的 build/Veyra.app 和 sunshine-ps5/Sunshine.app。优先使用 Releases 中的 macOS arm64 玩家包；只有我选择源码构建时，才按 BUILD.md 中的固定版本在独立目录构建，核对两个 App 的签名、包内动态库和 ps5-pair，运行离线手柄测试。保留已有设置和配对。需要授权或输入配对信息时，一次只告诉我一个本机操作，账号 ID 和 PIN 由我在本机输入。准备好后带我用开始串流.command 启动，在同一局域网连接，直到手机有画面、声音且手柄能控制 PS5。若缺少 Base64 Account ID，请教我如何在本机获取。若卡住，请告诉我具体卡在哪一步。

> 若要外出玩，先验收局域网音画和手柄。先检查路由器 WAN IPv4、实际出口 IPv4 和上级 NAT；公网 IPv4 可入站时，确认 Mac 的局域网地址预留、TCP/UDP 端口转发和域名 A 记录。若用 IPv6，检查手机网络、Mac 的首选非临时全局地址、AAAA 和指向 Mac 的防火墙规则。使用域名时核对权威与公共 DNS，只发布已验证可用的地址族。变更 DNS 或防火墙前告诉我具体目标、端口和协议，让我确认。最后让我关闭手机 Wi-Fi，用实际地址和域名分别测试；双栈可用时比较两条路线的稳定性、延迟和丢帧。换址后复核记录及规则目标。

</details>

## 开发与来源

[从源码构建与离线测试](BUILD.md) · [玩家包动态库、许可证和对应源码](BINARY-SOURCES.md)

## 上游与许可

- **Veyra for macOS** 提供 Apple Silicon 采集与预览，源自 Likely7 的 Veyra-NRVideo。固定版本采用 GPLv3，并保留各第三方组件的声明。[macOS 移植](https://github.com/FijshH/Veyra-macOS/tree/9be2eac7050977c8ddc12c9ccf98b9b755560b19) · [原始项目](https://github.com/Likely7/Veyra-NRVideo) · [第三方声明](https://github.com/FijshH/Veyra-macOS/blob/9be2eac7050977c8ddc12c9ccf98b9b755560b19/THIRD_PARTY_NOTICES.md) · [许可证](licenses/Veyra-GPL-3.0.txt)
- **Sunshine** 提供串流主机和编码。固定版本采用 GPLv3。[固定源码](https://github.com/SunshineStream/Sunshine/tree/17f39afe6aa9d48ad3d977e99d6462a20236e592) · [许可证](licenses/Sunshine-GPL-3.0.txt)
- **chiaki-ng / libchiaki** 提供 PS5 配对、唤醒与控制传输，使用带 OpenSSL 例外的 AGPLv3。[固定源码](https://github.com/chiaki-ng/chiaki-ng/tree/43728af2e639fecb8a7af1cd68c29820a40de973) · [许可证与例外原文](licenses/libchiaki-AGPL-3.0-only-OpenSSL.txt)
- **Moonlight** 提供 iOS 和 Android 客户端。[App Store](https://apps.apple.com/app/id1000551566) · [Google Play](https://play.google.com/store/apps/details?id=com.limelight)

## 项目许可与开发致谢

本项目新增的集成代码和文档采用 GPLv3。补丁涉及的上游代码保留原有版权和许可声明。2026 年 12 月的补丁调整了 Veyra 的预览与帧时序，并将 Sunshine 的 macOS 手柄输入接入 libchiaki。[项目许可证](LICENSE)

OpenAI Codex 协助完成了代码实现、测试和双语文档整理。真机验证由项目维护者完成。
