#!/bin/zsh
# 停止当前解压目录运行的定制 Sunshine，并收尾日志包装器与退出取证进程。
set -u
root=$(cd -P -- "$(dirname -- "$0")/.." && pwd) || exit 1
app="$root/sunshine-ps5/Sunshine.app/Contents/MacOS/Sunshine"
mode=${1:-ps5}
case "$mode" in
  ps5) conf="$root/sunshine-ps5/sunshine.conf" ;;
  mac) conf="$root/sunshine-ps5/sunshine-mac.conf" ;;
  *) echo '用法：stop-sunshine-ps5.command [ps5|mac]'; exit 2 ;;
esac
log="$HOME/Library/Logs/sunshine-ps5.log"
lock="$log.lock"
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

# 同一个二进制的两种模式互斥，错用停止入口时不要终止另一模式。
for pid in $(project_pids); do
  if ! /bin/ps -ww -p "$pid" -o command= | grep -Fq " $conf "; then
    echo '另一串流模式正在运行，请使用对应的停止入口。'
    exit 1
  fi
done

# 先停止 Sunshine 本体，包装器随后自行退出；残留的取证进程再补一刀。
stop_pidfile() {
  local file=$1 pid
  [[ -r "$file" ]] || return 0
  pid=$(<"$file")
  # 正常停止时包装器与取证进程会自行收尾，先给它们一点时间再补 TERM。
  for _ in {1..8}; do
    [[ -e "$file" ]] || break
    sleep .25
  done
  if [[ ! -e "$file" ]]; then return 0; fi
  pid=$(<"$file")
  if [[ "$pid" == <-> ]] && kill -0 "$pid" 2>/dev/null; then
    kill -TERM "$pid" 2>/dev/null || true
    for _ in {1..8}; do
      kill -0 "$pid" 2>/dev/null || break
      sleep .25
    done
  fi
  rm -f -- "$file"
}

for pid in $(project_pids); do
  kill -TERM "$pid" 2>/dev/null || true
done

result=0
for attempt in {1..20}; do
  if [[ -z "$(project_pids)" ]]; then
    echo '定制 Sunshine 已停止。'
    break
  fi
  if (( attempt == 20 )); then
    echo '等候超时，定制 Sunshine 仍在退出。'
    result=1
  fi
  sleep .25
done

stop_pidfile "$log.wrapper.pid"
stop_pidfile "$log.supervisor.pid"
printf '[%s] stop requested: script pid=%s ppid=%s\n' \
  "$(date '+%Y-%m-%dT%H:%M:%S%z')" "$$" "$PPID" >> "$log.stop-audit"
exit $result
