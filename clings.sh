#!/usr/bin/env bash
# clings: C exercises in the style of rustlings.
# Usage: ./clings.sh          -> runs up to the first unfinished exercise
#        ./clings.sh hint     -> shows the hints for the current exercise
#        ./clings.sh list     -> shows your progress
#        ./clings.sh verify   -> (maintenance) every solution passes and every exercise starts out failing
set -u
cd "$(dirname "$0")"
MARK="I AM NOT DONE"
CFLAGS="-std=c11 -Wall -Wextra -Werror -g -pthread -fsanitize=address,undefined -fno-sanitize-recover=all"
BIN=$(mktemp); trap 'rm -f "$BIN"' EXIT
mode="${1:-}"

# $1 = a .c file, or a folder with several .c files (multi-file exercises; built with make if it has a Makefile)
passes() {
  local sources=("$1"); [ -d "$1" ] && sources=("$1"/*.c)
  if [ -f "$1/Makefile" ]; then
    make -s -B -C "$1" OUT="$BIN" CFLAGS="$CFLAGS" 2>&1 || return 1
  else
    gcc $CFLAGS "${sources[@]}" -o "$BIN" 2>&1 || return 1
  fi
  # subshell with stderr discarded: hides bash's "Aborted" notice (the program's output goes to stdout)
  ( ASAN_OPTIONS=detect_leaks=1 timeout 20 "$BIN" 2>&1; exit $? ) 2>/dev/null
}

# Done = no mark and passing. The result is cached (.ok/) until the file changes.
done_() {
  grep -rqE "^// $MARK[[:space:]]*\$" "$1" && return 1
  local stamp=".ok/$(basename "$1")"
  [ -e "$stamp" ] && [ -z "$(find "$1" -newer "$stamp")" ] && return 0
  mkdir -p .ok; passes "$1" >/dev/null && touch "$stamp"
}

if [ "$mode" = verify ]; then
  bad=0
  for f in exercises/*; do
    s="solutions/${f#exercises/}"
    passes "$s" >/dev/null || { echo "solution does not pass: $s"; bad=1; }
    passes "$f" >/dev/null && { echo "exercise already passes at the start: $f"; bad=1; }
  done
  [ $bad = 0 ] && echo "ok"
  exit $bad
fi

for f in exercises/*; do
  if done_ "$f"; then
    [ "$mode" = list ] && echo "✅ $f"
    continue
  fi
  case "$mode" in
    list) echo "⏳ $f"; continue ;;
    hint) echo "💡 $f"; grep -rh '^// HINT: ' "$f" | sed 's|^// HINT: ||'; exit 0 ;;
  esac
  echo "❌ Current exercise: $f"; echo
  out=$(passes "$f"); rc=$?
  echo "$out"; echo
  if [ $rc = 0 ]; then
    echo "It compiles and passes! Delete the line '// $MARK' to move on."
  else
    [ $rc = 124 ] && echo "Took more than 20 seconds: is it an infinite loop?"
    echo "Not passing yet. Edit the file and run again (or: ./clings.sh hint)."
  fi
  exit 1
done
[ "$mode" = list ] || echo "🎉 All exercises completed!"
