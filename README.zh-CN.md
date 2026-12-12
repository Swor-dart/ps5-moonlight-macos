# 用 macOS 做串流主机，在 Moonlight 上玩 PS5

[English](README.md) · 简体中文

想在 iPhone 或 Android 手机上玩 PS5，又不想为了串流一直开着 Windows PC？一台常开的 Mac 和一张 HDMI 采集卡就能接收 PS5 的画面和声音。手柄连在手机上，定制 Sunshine 会把按键和摇杆输入经局域网送回 PS5。

```text
音画  PS5 → HDMI 采集卡 → Veyra 全屏预览 → Sunshine → Moonlight
输入  蓝牙手柄 → 手机 / Moonlight → Sunshine → libchiaki → PS5
```

## 玩家从这里开始

手机安装 Moonlight，iPhone 选 App Store，Android 选 Google Play。 [App Store](https://apps.apple.com/app/id1000551566) · [Google Play](https://play.google.com/store/apps/details?id=com.limelight)

Mac 端的 v0.1.0 提供源码。首次安装需要先构建定制 Sunshine 和 Veyra，构建完成后双击 `开始串流.command` 即可日常启动。如果已有本项目配套的完整运行包，可在该目录直接使用启动入口。

### 可以直接复制给 Mac 上的 AI 助手

> 请帮我在这台 Mac 上配置 https://github.com/Swor-dart/ps5-moonlight-macos ，目标是在手机 Moonlight 里打开 PS5 HDMI 并用手柄玩。先看 README.zh-CN.md 和 BUILD.md，检查 Mac 芯片、工具链，以及项目目录有没有可用的 build/Veyra.app 和 sunshine-ps5/Sunshine.app。如果下载的是源码，请按固定版本在独立目录构建，核对两个 App 的签名、包内动态库和 ps5-pair，运行离线手柄测试。保留已有设置和配对。需要授权或输入配对信息时，一次只告诉我一个本机操作，账号 ID 和 PIN 由我在本机输入。准备好后带我用开始串流.command 启动，在同一局域网连接，直到手机有画面、声音且手柄能控制 PS5。若卡住，请告诉我具体卡在哪一步。

## 这套集成做了什么

Veyra 负责采集预览和可选的画质处理，Sunshine 负责编码显示器画面和系统音频。这里提供 Veyra 的全屏、简体中文和帧时序补丁，以及 Sunshine 的单手柄 PS5 后端、配对工具和 macOS 启停脚本。PS5 后端通过 libchiaki 建立仅传控制的会话。主机明确返回待机状态时，后端可请求唤醒。

| 手柄操作 | PS5 动作 |
| --- | --- |
| 短按菜单键，随后松开 | Options |
| 按住菜单键约一秒 | PS 键，打开控制中心 |
| 先按住菜单键，一秒内按下左摇杆（L3） | 点击触摸板 |
| 单按 L3 | 保留游戏原有的 L3 动作 |

支持一台主机、一名玩家和一个手柄。触摸板支持点击。滑动、陀螺仪、震动和自适应扳机反馈尚未接入。

## 如何使用

这是源码与补丁版本。准备支持 macOS 的 HDMI 音视频采集卡、Apple Silicon Mac、已启用远程游玩的 PS5，以及安装 Moonlight 的手机 和兼容手柄。先按构建说明取得固定版本并生成两个 App。[构建与离线测试](BUILD.md)

1. 在 Mac 上给 Veyra 授予相机和麦克风权限，给 Sunshine 授予屏幕与系统音频录制权限。
2. 用构建出的 `ps5-pair` 在本机终端配对 PS5。双击根目录的 `开始串流.command` 后，在 Moonlight 中添加 Mac，并在 Sunshine 本机管理界面完成客户端配对。
3. 在 Veyra 选择采集卡的视频源和音频源，用 ⌘⇧F 在 Sunshine 采集的显示器上全屏。Sunshine 会把这块屏幕上的其他窗口和通知也传给客户端。
4. 将手柄连到手机，在 Moonlight 打开 `PS5 HDMI`。结束时运行 `./停止串流.command`。现有 Sunshine 用户请先确认自己的应用列表含有该入口，启动脚本只在列表缺失时安装样例。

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
