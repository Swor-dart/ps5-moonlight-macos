#!/bin/zsh
set -eu
root=$(cd -P -- "$(dirname -- "$0")" && pwd)
pair="$root/sunshine-ps5/Sunshine.app/Contents/MacOS/ps5-pair"
if [[ ! -x "$pair" ]]; then
  echo '请下载并完整解压 macOS arm64 玩家包。 Download and extract the macOS arm64 player ZIP.'
  exit 1
fi
echo '输入 PS5 在家庭局域网的 IPv4 地址。 Enter the LAN IPv4 address shown on your PS5.'
IFS= read -r console_ipv4
unset PS5_PAIR_LOG
exec "$pair" "$console_ipv4"
