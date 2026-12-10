// Advent of Code 2026, day 02: https://adventofcode.com/2026/day/2
#include "aoc.hpp"

#include <cstdint>
#include <string_view>

constexpr std::string_view LOOKUP_STRING = "roygbv";

namespace {

constexpr std::int64_t part1(std::string_view input) {
    uint64_t total = 0;
    const size_t n = static_cast<size_t>(LOOKUP_STRING.size());
    size_t curr = 0;

    for(char target : input) {
        std::size_t found = LOOKUP_STRING.find(target);
        if(found == std::string_view::npos) {
            continue;
        }

        // Forward distance on a cycle of length n, always in [1,n]:
        // shifting by -1 before modulo and +1 after maps a difference of 0
        // (same color) to n instaed of 0. unsigned is safe only because
        // curr < n (found - curr + n - 1) lies in [0, 2n - 2], so any wrap cancels
        total += ((found - curr + n - 1) % n) + 1;
        curr = found;
    }

    return total;
}

std::int64_t part2(std::string_view input) {
    (void)input;
    return 0;
}

}  // namespace

int main(int argc, char** argv) { 

    static_assert(part1("roygbv") == 11);
    static_assert(part1("vbgyor") == 30);
    static_assert(part1("vvvvvv") == 35);

    return aoc::run(argc, argv, part1, part2);
}
