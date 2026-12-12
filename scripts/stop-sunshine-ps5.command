#!/bin/zsh
# 停止当前解压目录运行的定制 Sunshine。
set -u
root=$(cd -P -- "$(dirname -- "$0")/.." && pwd) || exit 1
app="$root/sunshine-ps5/Sunshine.app/Contents/MacOS/Sunshine"
lock="$HOME/Library/Logs/sunshine-ps5.log.lock"
if ! mkdir -p -- "${lock:h}" || ! zmodload zsh/system || ! touch "$lock" || ! zsystem flock -t 12 "$lock"; then
  echo '无法取得 Sunshine 启停锁。'
  exit 1
fi

project_pids() {
  local pid
  for pid in $(pgrep -x Sunshine); do
    if lsof -a -p "$pid" -d txt -Fn 2>/dev/null | grep -Fxq "n$app"; then
      echo "$pid"
    fi
  done
}

for pid in $(project_pids); do
  kill -TERM "$pid" 2>/dev/null || true
done
for attempt in {1..20}; do
  if [[ -z "$(project_pids)" ]]; then
    echo '定制 Sunshine 已停止。'
    exit 0
  fi
  sleep .25
done
echo '等候超时，定制 Sunshine 仍在退出。'
exit 1
