# Advent of Code (C++23)

```
aoc/
├── CMakeLists.txt        # auto-discovers every YYYY/dayDD folder
├── CMakePresets.json     # dev (ASan+UBSan) and release (for timing)
├── common/aoc.hpp        # tiny harness: read input, run parts, print + time
├── template/main.cpp     # copied by new_day.sh
├── scripts/
│   ├── new_day.sh        # scaffold a day + fetch input
│   ├── fetch.sh          # download input (cached)
│   └── run.sh            # build + run one day
├── inputs/               # gitignored: inputs/YYYY/DD.txt
└── 2025/
    └── day01/
        ├── main.cpp
        ├── example1.txt
        ├── example1.expected   # line 1 = part 1, line 2 = part 2, "?" = unchecked
        └── scratch.py          # optional Python prototype
```

## One-time setup

```sh
cmake --preset dev
ln -s build/dev/compile_commands.json .   # clangd
echo 'YOUR_SESSION_COOKIE' > .session      # browser dev tools -> cookie "session"
export AOC_CONTACT='you@example.com'       # sent in the User-Agent, as AoC asks
```

Also edit the `github.com/your-handle/aoc` part of the User-Agent in `scripts/fetch.sh`.

## Daily loop

```sh
scripts/new_day.sh 2025 7        # creates 2025/day07, fetches input
# paste the example into example1.txt, its answer into example1.expected
ctest --preset dev               # all examples, every day (or: -L y2025_d07)
scripts/run.sh 2025 7 ex         # run on example1.txt
scripts/run.sh 2025 7            # run on the real input
PRESET=release scripts/run.sh 2025 7   # real timing, no sanitizers
```

Each day's executable is `yYYYY_dDD` and takes an optional input path.
Answers go to stdout as `Part N: <answer>`, timings to stderr.
`part1`/`part2` can return any type `std::format` can print, so string answers work too.

## Conventions

- Part 1 and Part 2 live in the same `main.cpp`. Add more examples as `example2.txt` +
  `example2.expected`; Part 2 often has its own example (put `?` on line 1).
- `common/aoc.hpp` stays tiny on purpose. A helper only moves there after you've written it
  on three separate days.
- Inputs are never committed (AoC asks people not to publish them).

Everybody thank claude for generating this setup 👏
