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

### 局域网与外网串流

**在家玩**　让手机和 Mac 接入同一局域网，在 Moonlight 里添加 **Mac 的局域网 IP**。PS5 与 Mac 之间的配对和手柄回传也走局域网。在家使用无需设置域名或路由器公网入站规则。

**外出玩，先看家里的公网 IPv4。** 如果家用路由器有可从外网入站的公网 IPv4，建议先走 IPv4。在路由器上给 Mac 预留固定的局域网 IPv4，把下表的端口按协议转发到这台 Mac。手机关闭 Wi-Fi，在 Moonlight 中手动添加家里的公网 IPv4。若公网地址会变，可让 ddns-go 更新串流域名的 **A 记录**，以后在手机上填域名即可。

**遇到上级路由或运营商 NAT 时**，先比较路由器的 WAN IPv4 和家宽实际出口 IPv4。WAN 是私网地址、落在运营商共享地址段 `100.64.0.0/10`，或两者不一致时，检查上一级光猫或路由器。若公网 IPv4 在自家光猫，可在两级设备完成转发；若公网入口由运营商控制（CGNAT），单改家用路由器不能建立入站映射，可向运营商申请公网 IPv4，或使用下方 IPv6 路线。[共享地址段说明](https://www.rfc-editor.org/rfc/rfc6598)

**公网 IPv6 可直连时**，确认 Mac 有当前有效的全局 IPv6，外出的手机网络也能访问 IPv6。在路由器的 IPv6 防火墙中放行到这台 Mac，手机添加 Mac 的公网 IPv6；动态地址用 ddns-go 更新域名的 **AAAA 记录**。两条路线都通时，分别用地址在移动网络实测，选连接稳定、延迟和丢帧较低的一条。

| 本版本默认入站端口 | 目标 |
| --- | --- |
| TCP 47984、47989、48010 | 串流 Mac |
| UDP 47998–48000 | 串流 Mac |

调整过 Sunshine 基准端口时按实际配置换算。Sunshine 管理端 47990 和 ddns-go 管理端仅留本机。ddns-go 负责更新 DNS，串流的 TCP 和 UDP 由手机直连家庭网络。使用 Cloudflare 时，串流主机名选 **仅 DNS（灰云）**；已有网站可继续使用单独的反代域名。[ddns-go](https://github.com/jeessy2/ddns-go) · [Cloudflare DNS](https://developers.cloudflare.com/dns/proxy-status/) · [Sunshine port mappings](https://github.com/SunshineStream/Sunshine/blob/17f39afe6aa9d48ad3d977e99d6462a20236e592/src/upnp.cpp)

### 可以直接复制给 Mac 上的 AI 助手

> 请帮我在这台 Mac 上配置 https://github.com/Swor-dart/ps5-moonlight-macos ，目标是在手机 Moonlight 里打开 PS5 HDMI 并用手柄玩。先看 README.zh-CN.md，检查 Mac 芯片、系统版本，以及项目目录有没有可用的 build/Veyra.app 和 sunshine-ps5/Sunshine.app。优先使用 Releases 中的 macOS arm64 玩家包；只有我选择源码构建时，才按固定版本在独立目录构建，核对两个 App 的签名、包内动态库和 ps5-pair，运行离线手柄测试。保留已有设置和配对。需要授权或输入配对信息时，一次只告诉我一个本机操作，账号 ID 和 PIN 由我在本机输入。准备好后带我用开始串流.command 启动，在同一局域网连接，直到手机有画面、声音且手柄能控制 PS5。若卡住，请告诉我具体卡在哪一步。

> 若要外出玩，先验收局域网音画和手柄。先检查路由器 WAN IPv4、实际出口 IPv4 和上级 NAT；公网 IPv4 可入站时，确认 Mac 的局域网地址预留、TCP/UDP 端口转发和域名 A 记录。若用 IPv6，检查手机网络、Mac 的首选非临时全局地址、AAAA 和指向 Mac 的防火墙规则。使用域名时核对权威与公共 DNS，只发布已验证可用的地址族。变更 DNS 或防火墙前告诉我具体目标、端口和协议，让我确认。最后让我关闭手机 Wi-Fi，用实际地址和域名分别测试；双栈可用时比较两条路线的稳定性、延迟和丢帧。换址后复核记录及规则目标。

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
