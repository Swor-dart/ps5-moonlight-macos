#!/bin/zsh
set -eu
root=$(cd -P -- "$(dirname -- "$0")" && pwd)
exec "$root/scripts/stop-sunshine-ps5.command" mac
