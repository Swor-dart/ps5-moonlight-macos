#!/bin/zsh
set -eu
root=$(cd -- "$(dirname -- "$0")" && pwd)
exec "$root/scripts/start-ps5-stream.command"
