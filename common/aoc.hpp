// Minimal harness: reads the input, runs both parts, prints answers and timings.
// Deliberately NO parsing helpers here; write those per day, and only promote one
// into this header once you've needed it on three different days.
#pragma once

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <format>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

namespace aoc {

inline std::string read_file(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        std::fprintf(stderr, "cannot open %s (run scripts/fetch.sh?)\n", path.c_str());
        std::exit(1);
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return std::move(ss).str();
}

template <typename F>
void run_part(int n, F&& f, std::string_view input) {
    const auto t0 = std::chrono::steady_clock::now();
    const auto answer = f(input);
    const auto t1 = std::chrono::steady_clock::now();
    const auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
    // Answer on its own line so CTest can match "Part N: <answer>"; timing goes to stderr.
    std::fputs(std::format("Part {}: {}\n", n, answer).c_str(), stdout);
    std::fputs(std::format("  (part {} took {} us)\n", n, us).c_str(), stderr);
}

// Usage: ./yYYYY_dDD [input-file]   (defaults to inputs/YYYY/DD.txt)
template <typename P1, typename P2>
int run(int argc, char** argv, P1&& part1, P2&& part2) {
    const std::string path = argc > 1
        ? std::string(argv[1])
        : std::format("{}/inputs/{}/{}.txt", AOC_ROOT, AOC_YEAR, AOC_DAY);
    const std::string input = read_file(path);
    run_part(1, part1, input);
    run_part(2, part2, input);
    return 0;
}

}  // namespace aoc
