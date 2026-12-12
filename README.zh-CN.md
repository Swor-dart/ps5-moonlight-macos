# 用 macOS 做串流主机，在 Moonlight 上玩 PS5

[English](README.md) · 简体中文

想在 iPhone 或 Android 手机上玩 PS5，又不想为了串流一直开着 Windows PC？一台常开的 Mac 和一张 HDMI 采集卡就能接收 PS5 的画面和声音。手柄连在手机上，定制 Sunshine 会把按键和摇杆输入经局域网送回 PS5。

```text
音画  PS5 → HDMI 采集卡 → Veyra 全屏预览 → Sunshine → Moonlight
输入  蓝牙手柄 → 手机 / Moonlight → Sunshine → libchiaki → PS5
```

## 玩家从这里开始

手机安装 Moonlight，iPhone 选 App Store，Android 选 Google Play。 [App Store](https://apps.apple.com/app/id1000551566) · [Google Play](https://play.google.com/store/apps/details?id=com.limelight)

Apple Silicon、macOS 27.2 或更高版本可直接下载免编译包。[下载 Mac 玩家包](https://github.com/Swor-dart/ps5-moonlight-macos/releases/download/v0.1.1/PS5-Moonlight-macOS-arm64.zip)

1. 完整解压 ZIP，把整个文件夹移到想长期使用的位置。双击 `开始串流.command`。根据系统提示，为 Sunshine 开启屏幕与系统音频录制，为 Veyra 开启相机和麦克风。授权后如需重启，使用同目录的停止和开始入口。
2. 首次连接时，双击 `配对PS5.command`。按终端提示输入 PS5 的局域网 IPv4 地址、PSN account ID（8 字节小端 Base64）和主机「设置 → 系统 → 远程游玩 → 关联设备」显示的八位码。已有配对可跳过。
3. 在 Veyra 选好采集卡的音视频源，按 ⌘⇧F 全屏。在同一局域网的手机上打开 Moonlight，添加 Mac；首次使用时，在 Mac 浏览器中打开 `https://localhost:47990` 建立管理账号并批准手机显示的四位 PIN。手柄连手机，打开 `PS5 HDMI` 开始游玩。
4. 用完双击 `停止串流.command`。本包使用本地临时签名。首次打开如被 macOS 拦截，可在核对下载来源后使用系统「隐私与安全性」中针对此项目的「仍要打开」。

### 在家用 Wi-Fi，外出用 IPv6

**在家玩**　让手机和 Mac 接入同一局域网，在 Moonlight 里添加 **Mac 的局域网 IP**。PS5 与 Mac 之间的配对和手柄回传也走局域网。在家使用无需设置域名或路由器公网入站规则。

**外出玩**　如果 Mac 有公网可路由的 IPv6，手机的移动网络也有 IPv6，可以在 Moonlight 里手动添加 Mac 的公网 IPv6 或专用串流域名。地址会变时，可让 ddns-go 将域名的 AAAA 更新为 **Mac 当前有效的全局 IPv6**。使用 Cloudflare 时，将这个主机名设为 **仅 DNS（灰云）**。ddns-go 负责更新地址，手机通过 TCP 和 UDP 直连 Mac；普通网站的 HTTP 反向代理只能处理其中的网页流量。已有网站或反代可继续使用自己的主机名。

路由器的 IPv6 入站规则只放行到串流 Mac。此版本默认使用 TCP 47984、47989、48010 和 UDP 47998–48000。若调整过 Sunshine 基准端口，请按实际配置换算。Sunshine 管理端 47990 和 ddns-go 管理端仅供本机管理。[ddns-go](https://github.com/jeessy2/ddns-go) · [Cloudflare DNS](https://developers.cloudflare.com/dns/proxy-status/) · [Sunshine port mappings](https://github.com/SunshineStream/Sunshine/blob/17f39afe6aa9d48ad3d977e99d6462a20236e592/src/upnp.cpp)

### 可以直接复制给 Mac 上的 AI 助手

> 请帮我在这台 Mac 上配置 https://github.com/Swor-dart/ps5-moonlight-macos ，目标是在手机 Moonlight 里打开 PS5 HDMI 并用手柄玩。先看 README.zh-CN.md，检查 Mac 芯片、系统版本，以及项目目录有没有可用的 build/Veyra.app 和 sunshine-ps5/Sunshine.app。优先使用 Releases 中的 macOS arm64 玩家包；只有我选择源码构建时，才按固定版本在独立目录构建，核对两个 App 的签名、包内动态库和 ps5-pair，运行离线手柄测试。保留已有设置和配对。需要授权或输入配对信息时，一次只告诉我一个本机操作，账号 ID 和 PIN 由我在本机输入。准备好后带我用开始串流.command 启动，在同一局域网连接，直到手机有画面、声音且手柄能控制 PS5。若卡住，请告诉我具体卡在哪一步。

> 如果我还要在外面玩，请先确认局域网已经出画、有声、手柄可控，再检查 Mac 有线或无线接口上的首选、非临时全局 IPv6，以及手机移动网络是否支持 IPv6。若要用域名，核对 ddns-go 或现有 DDNS 更新的 AAAA 是否指向这台 Mac；若地址已弃用或候选不唯一，先查清再更新。检查权威 DNS 与公共解析结果、Cloudflare 的仅 DNS 状态、路由器和 Mac 生效的 TCP/UDP 规则。在改 DNS 或防火墙前说明具体记录、目标设备和端口，让我确认。最后让我关闭手机 Wi-Fi，用移动数据实测音画与手柄；前缀变化后再核对 AAAA 和规则的目标地址。

## 这套集成做了什么

Veyra 负责采集预览和可选的画质处理，Sunshine 负责编码显示器画面和系统音频。这里提供 Veyra 的全屏、简体中文和帧时序补丁，以及 Sunshine 的单手柄 PS5 后端、配对工具和 macOS 启停脚本。PS5 后端通过 libchiaki 建立仅传控制的会话。主机明确返回待机状态时，后端可请求唤醒。

| 手柄操作 | PS5 动作 |
| --- | --- |
| 短按菜单键，随后松开 | Options |
| 按住菜单键约一秒 | PS 键，打开控制中心 |
| 先按住菜单键，一秒内按下左摇杆（L3） | 点击触摸板 |
| 单按 L3 | 保留游戏原有的 L3 动作 |

支持一台主机、一名玩家和一个手柄。触摸板支持点击。滑动、陀螺仪、震动和自适应扳机反馈尚未接入。

[玩家包动态库、许可证和对应源码](BINARY-SOURCES.md)

## 从源码构建

自行开发或修改补丁时，请使用固定版本。[构建与离线测试](BUILD.md)

## 画质

在游戏预览场景里，Veyra 的 macOS 版本在超分和补帧效果上仍有改进空间。

## 上游与许可

- **Veyra for macOS** 提供 Apple Silicon 采集与预览，源自 Likely7 的 Veyra-NRVideo。固定版本采用 GPLv3，并保留各第三方组件的声明。[macOS 移植](https://github.com/FijshH/Veyra-macOS/tree/9be2eac7050977c8ddc12c9ccf98b9b755560b19) · [原始项目](https://github.com/Likely7/Veyra-NRVideo) · [第三方声明](https://github.com/FijshH/Veyra-macOS/blob/9be2eac7050977c8ddc12c9ccf98b9b755560b19/THIRD_PARTY_NOTICES.md) · [许可证](licenses/Veyra-GPL-3.0.txt)
- **Sunshine** 提供串流主机和编码。固定版本采用 GPLv3。[固定源码](https://github.com/SunshineStream/Sunshine/tree/17f39afe6aa9d48ad3d977e99d6462a20236e592) · [许可证](licenses/Sunshine-GPL-3.0.txt)
- **chiaki-ng / libchiaki** 提供 PS5 配对、唤醒与控制传输，使用带 OpenSSL 例外的 AGPLv3。[固定源码](https://github.com/chiaki-ng/chiaki-ng/tree/43728af2e639fecb8a7af1cd68c29820a40de973) · [许可证与例外原文](licenses/libchiaki-AGPL-3.0-only-OpenSSL.txt)
- **Moonlight** 提供 iOS 和 Android 客户端。[App Store](https://apps.apple.com/app/id1000551566) · [Google Play](https://play.google.com/store/apps/details?id=com.limelight)

## 项目许可与开发致谢

本项目新增的集成代码和文档采用 GPLv3。补丁涉及的上游代码保留原有版权和许可声明。2026 年 12 月的补丁调整了 Veyra 的预览与帧时序，并将 Sunshine 的 macOS 手柄输入接入 libchiaki。[项目许可证](LICENSE)

OpenAI Codex 协助完成了代码实现、测试和双语文档整理。真机验证由项目维护者完成。
