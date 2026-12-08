// Advent of Code 2026, day 01: https://adventofcode.com/2026/day/1
#include "aoc.hpp"

#include <cstdint>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <iostream>

namespace {

std::unordered_map<int, int> get_direct_ints(std::string_view input) {
    std::unordered_map<int, int> map;

    const char* ptr = input.data();
    const char* end = input.data() + input.size();

    while (ptr < end) {
        // 1. Skip any whitespace, nl, or commas
        while (ptr < end && (*ptr == ' ' || *ptr == '\n' || *ptr == '\r' || *ptr == '\t' || *ptr == ',')) {
            ++ptr;
        }

        if (ptr == end) break;

        // 2. Parse the integer directlty from string view
        int id = 0;
        auto [next_ptr, ec] = std::from_chars(ptr, end, id);

        if (ec == std::errc{}) {
            map[id]++;
            ptr = next_ptr;
        } 
        else {
            ++ptr;
        }
    }
    return map;
}


// Return any formattable type (integer, std::string, ...).
std::int64_t part1(std::string_view input) {

    std::unordered_map<int, int> counts = get_direct_ints(input); 
    (void)input;

    std::vector<std::pair<int, int>> top_3(std::min<size_t>(3, counts.size()));

    std::ranges::partial_sort_copy(
            counts,
            top_3,
            std::ranges::greater{},
            &std::pair<const int, int>::second,
            &std::pair<int, int>::second
    );
 
    return std::ranges::fold_left(
            top_3,
            1LL,
            [](long long acc, const auto& entry) {
            return acc * entry.first;
            }
    );
}

std::int64_t part2(std::string_view input) {
    std::unordered_map<int, int> counts = get_direct_ints(input); 
    (void)input;

    std::vector<std::pair<int, int>> top_3(std::min<size_t>(3, counts.size()));

    std::ranges::partial_sort_copy(
            counts,
            top_3,
            std::ranges::less{},
            &std::pair<const int, int>::second,
            &std::pair<int, int>::second
    );
 
    return std::ranges::fold_left(
            top_3,
            1LL,
            [](long long acc, const auto& entry) {
            return acc * entry.first;
            }
    );
}

}  // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, part1, part2); }
