#!/bin/zsh
# 启动 Veyra 并记录逐帧时序（采集 → 呈现），用于排查画面抖动。
# 日志：/tmp/veyra-frame-<pid>.csv。关闭 Veyra 后写入 SUMMARY 行。
set -e
cd "$(dirname "$0")/.."
export VEYRA_FRAME_LOG=1
exec ./build/Veyra.app/Contents/MacOS/VeyraMac
