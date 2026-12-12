#!/bin/zsh
# 日常串流入口。沿用项目的 Sunshine 启动检查和 Veyra 应用。
set -eu
root=$(cd -P -- "$(dirname -- "$0")/.." && pwd)
veyra="$root/build/Veyra.app"
if [ ! -d "$veyra" ]; then echo "找不到 $veyra"; exit 1; fi

"$root/scripts/start-sunshine-ps5.command"
open --env VEYRA_FRAME_LOG=0 "$veyra"
