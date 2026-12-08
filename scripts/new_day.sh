#!/usr/bin/env bash
# Scaffold YYYY/dayDD from the template, try to fetch the input, reconfigure CMake.
#   scripts/new_day.sh 2025 7
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
year="${1:?usage: new_day.sh YEAR DAY}"
day="$((10#${2:?usage: new_day.sh YEAR DAY}))"
dd="$(printf '%02d' "$day")"
dir="$root/$year/day$dd"

if [[ -e "$dir/main.cpp" ]]; then
  echo "$dir/main.cpp already exists, not overwriting" >&2
else
  mkdir -p "$dir"
  sed -e "s/YEAR/$year/g" -e "s/DAYNUM/$day/g" -e "s/DAY/$dd/g" \
    "$root/template/main.cpp" > "$dir/main.cpp"
  : > "$dir/example1.txt"
  printf '?\n?\n' > "$dir/example1.expected"
  echo "created $dir/{main.cpp,example1.txt,example1.expected}"
fi

if [[ -d "$root/build/dev" ]]; then
  cmake --preset dev >/dev/null && echo "reconfigured; target: y${year}_d${dd}"
fi
