#!/usr/bin/env bash
# Build and run one day.
#   scripts/run.sh 2025 7            -> real input, dev build (sanitizers)
#   scripts/run.sh 2025 7 ex         -> example1.txt   (ex2 -> example2.txt)
#   scripts/run.sh 2025 7 path.txt   -> any file
#   PRESET=release scripts/run.sh 2025 7   -> optimised build, for timing
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
year="${1:?usage: run.sh YEAR DAY [ex|file]}"
day="$((10#${2:?usage: run.sh YEAR DAY [ex|file]}))"
dd="$(printf '%02d' "$day")"
preset="${PRESET:-dev}"
target="y${year}_d${dd}"

[[ -d "$root/build/$preset" ]] || cmake --preset "$preset" -S "$root" >/dev/null
cmake --build "$root/build/$preset" --target "$target"

arg=()
case "${3:-}" in
  "")  ;;
  ex*) n="${3#ex}"; arg=("$root/$year/day$dd/example${n:-1}.txt") ;;
  *)   arg=("$3") ;;
esac
"$root/build/$preset/$target" "${arg[@]}"
