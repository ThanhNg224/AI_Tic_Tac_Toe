#!/bin/sh
set -eu
game=$1
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
save="$tmp/match with spaces.txt"

{
    # No match yet; then play a deterministic two-player game.
    printf '4\n1\n0 0\n1 0\n0 1\n1 1\n0 2\n1 2\n0 3\n1 3\n0 4\n'
    printf '4\n%s\n4\n%s\n3\n%s\n6\n' "$save" "$save" "$save"
} | "$game" > "$tmp/transcript"

printf '0 0 X\n1 0 O\n0 1 X\n1 1 O\n0 2 X\n1 2 O\n0 3 X\n1 3 O\n0 4 X\n' > "$tmp/expected"
diff -u "$tmp/expected" "$save"
grep -q 'Finish a match before saving' "$tmp/transcript"
grep -q 'Player X wins' "$tmp/transcript"
grep -q 'Replay saved' "$tmp/transcript"
grep -q 'Could not save replay' "$tmp/transcript"
grep -q 'Replay finished' "$tmp/transcript"
