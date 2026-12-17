#!/bin/zsh
# 手动启动定制 Sunshine：默认 PS5，mac 模式使用原生 Mac 键鼠；无开机自启。
# 前提：系统设置 → 隐私与安全性 → 屏幕与系统音频录制，勾选
#   当前解压目录下 sunshine-ps5/Sunshine.app
# 日志：~/Library/Logs/sunshine-ps5.log ；Web 面板：https://localhost:47990
set -u
umask 077
root=$(cd -P -- "$(dirname -- "$0")/.." && pwd) || exit 1
assets="$root/sunshine-ps5"
APP="$assets/Sunshine.app/Contents/MacOS/Sunshine"
mode=${1:-ps5}
extra=()
case "$mode" in
  ps5) CONF="$assets/sunshine.conf"; label="PS5 HDMI" ;;
  mac) CONF="$assets/sunshine-mac.conf"; label="Mac Desktop"; extra=("file_apps=$assets/apps-mac.json") ;;
  *) echo '用法：start-sunshine-ps5.command [ps5|mac]'; exit 2 ;;
esac
if [[ "$mode" == mac && ! -r "$assets/apps-mac.json" ]]; then echo '缺少 Mac 应用列表。'; exit 1; fi
LOG="$HOME/Library/Logs/sunshine-ps5.log"
state="$HOME/.config/sunshine"

if [ ! -x "$APP" ]; then echo "找不到 $APP"; exit 1; fi
if [ ! -r "$CONF" ]; then echo "无法读取 $CONF"; exit 1; fi

if ! mkdir -p -- "${LOG:h}" || ! zmodload zsh/system || ! touch "$LOG.lock" || ! zsystem flock -t 12 "$LOG.lock"; then
  echo "无法取得 Sunshine 启动锁。"
  exit 1
fi

listener_pids() {
  lsof -nP -iTCP:47989 -sTCP:LISTEN -t 2>/dev/null | sort -u
}

is_project_sunshine() {
  [[ "$1" == <-> ]] &&
    lsof -a -p "$1" -d txt -Fn 2>/dev/null | grep -Fxq "n$APP"
}

listeners=$(listener_pids)
if [ -n "$listeners" ]; then
  if is_project_sunshine "$listeners"; then
    if /bin/ps -ww -p "$listeners" -o command= | grep -Fq " $CONF "; then
      echo "$label 模式已在运行。"
      exit 0
    fi
    echo '另一串流模式已在运行，请先用对应的停止入口退出。'
    exit 1
  fi
  echo "端口 47989 被其他程序占用。"
  lsof -nP -iTCP:47989 -sTCP:LISTEN
  exit 1
fi

if [[ "$mode" == ps5 && ! -e "$state/apps.json" ]]; then
  mkdir -p -- "$state" && cp -n -- "$assets/apps.json" "$state/apps.json" || exit 1
fi
if ! touch "$LOG"; then echo "无法写入 $LOG"; exit 1; fi
if [ ! -x /usr/bin/python3 ]; then echo '找不到 /usr/bin/python3，无法启动退出取证。'; exit 1; fi
marker="--- Sunshine $(date '+%Y-%m-%dT%H:%M:%S%z') 启动 $$ ($mode) ---"
# supervises the log writer in a separate session, so a SIGKILL of the writer
# still leaves a wait status in the log. Both stay independent of the window.
if ! /usr/bin/perl -MPOSIX=setsid -e '
  my $pid = fork();
  defined $pid or die "fork: $!";
  exit 0 if $pid;
  setsid() >= 0 or die "setsid: $!";
  exec "/usr/bin/python3", @ARGV or die "python3: $!";
' "$root/scripts/supervise-sunshine.py" "$LOG" -- \
  /bin/zsh "$root/scripts/log-sunshine.zsh" "$LOG" "$marker" \
  "$APP" "$CONF" "log_path=$LOG" "${extra[@]}" </dev/null >/dev/null 2>&1; then
  echo '无法在后台启动 Sunshine。'
  exit 1
fi
sleep 6

logs=()
if [[ -r "$LOG.1" ]]; then logs+=("$LOG.1"); fi
logs+=("$LOG")
if awk -v marker="$marker" '
  $0 == marker { recent = 1 }
  recent && /No screen capture permission/ { denied = 1 }
  END { exit !denied }
' "${logs[@]}"; then
  echo "缺少「屏幕与系统音频录制」权限，正在打开设置面板…"
  open "x-apple.systempreferences:com.apple.preference.security?Privacy_ScreenCapture"
  exit 2
fi
if is_project_sunshine "$(listener_pids)"; then
  echo "Sunshine $label 已启动：https://localhost:47990（日志 $LOG）"
else
  echo "未检测到定制 Sunshine 的监听，请在本机查看 $LOG"
  exit 1
fi
