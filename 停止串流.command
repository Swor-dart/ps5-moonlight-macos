#!/bin/zsh
# 结束串流，随后退出本目录的 Veyra。
set -eu
root=$(cd -P -- "$(dirname -- "$0")" && pwd)
"$root/scripts/stop-sunshine-ps5.command"
veyra_pid=''
if [[ -d "$root/build/Veyra.app" ]]; then
  veyra_pid=$(/usr/bin/osascript -l JavaScript - "$root/build/Veyra.app" <<'JXA'
ObjC.import('AppKit');

function run(args) {
    const path = args[0];
    const bundle = $.NSBundle.bundleWithPath(path);

    const apps = $.NSRunningApplication.runningApplicationsWithBundleIdentifier(bundle.bundleIdentifier);
    for (let index = 0; index < apps.count; index++) {
        const app = apps.objectAtIndex(index);
        if (ObjC.unwrap(app.bundleURL.path) !== path) continue;
        if (!app.terminate && !app.terminated) throw new Error('Veyra 未接受退出请求。');
        return app.processIdentifier;
    }
    return '';
}
JXA
  )
fi
for attempt in {1..20}; do
  if [[ -z "$veyra_pid" ]] || ! kill -0 "$veyra_pid" 2>/dev/null; then
    echo 'Veyra 已停止。'
    exit 0
  fi
  sleep .25
done
echo '等候超时，Veyra 仍在退出。'
exit 1
