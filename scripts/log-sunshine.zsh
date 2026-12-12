#!/bin/zsh
# Merge Sunshine and PS5 diagnostics, retaining at most two 5 MiB files.
set -eu
unsetopt multibyte
umask 077
log=$1
marker=$2
shift 2
limit=$((5 * 1024 * 1024))

zmodload zsh/system
touch "$log.writer.lock"
zsystem flock -t 4 "$log.writer.lock"
: >> "$log"

for file in "$log" "$log.1"; do
  if [[ -f "$file" ]] && (( $(stat -f %z "$file") > limit )); then
    recent=$(mktemp "$log.trim.XXXXXX")
    tail -c "$limit" "$file" > "$recent"
    mv -f -- "$recent" "$file"
  fi
done

size=$(stat -f %z "$log")
{
  print -r -- "$marker"
  exit_code=0
  SUNSHINE_PS5_STDIO_LOG=1 /usr/bin/caffeinate -dims "$@" || exit_code=$?
  printf '[%s] Sunshine supervisor: exit code %d\n' "$(date '+%Y-%m-%dT%H:%M:%S%z')" "$exit_code"
} 2>&1 | while IFS= read -r line || [[ -n "$line" ]]; do
  if (( ${#line} >= limit )); then
    line="${line[1,limit-16]} [truncated]"
  fi
  bytes=$(( ${#line} + 1 ))
  if (( size + bytes > limit )); then
    mv -f -- "$log" "$log.1"
    size=0
  fi
  print -r -- "$line" >> "$log"
  size=$((size + bytes))
done
