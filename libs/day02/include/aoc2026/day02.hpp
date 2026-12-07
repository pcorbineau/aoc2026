#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc2026::day02 {
inline constexpr std::string_view word = "roygbv";

// Index of a colour in `word`, kept distinct from the `char` colour itself
struct Position {
    usize value;
};

struct DistanceResult {
    usize    distance;
    Position next_position;
};

[[nodiscard]] constexpr auto distance(
    Position position,
    char     target
) -> DistanceResult {
    const auto target_pos = index_of(word, target);
    const auto distance   = ((target_pos + word.size() - position.value - 1) % word.size()) + 1;
    return {
        .distance      = distance,
        .next_position = Position{target_pos},
    };
}

[[nodiscard]] constexpr auto total_distance(std::string_view stripped_string) -> Result {
    if (stripped_string.empty()) { return 0; }
    const auto step = [](const auto& pair) {
        const auto [previous, current] = pair;
        return static_cast<Result>(distance(Position{index_of(word, previous)}, current).distance);
    };
    return static_cast<Result>(distance(Position{0}, stripped_string.front()).distance)
         + sum(stripped_string | std::views::pairwise | std::views::transform(step));
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> Result {
    return total_distance(strip(input));
}

[[nodiscard]] constexpr auto part2(std::string_view input) -> Result {
    std::string stripped{strip(input)};
    // we want to rearrange the string so that it each character is in the max
    // distance from the previous one
    std::ranges::sort(stripped, [](const char a, const char b) {
        return distance(Position{0}, a).distance > distance(Position{0}, b).distance;
    });
    return total_distance(stripped);
}

namespace tests {

inline constexpr auto input_1_1 = R"(obbvb)";
inline constexpr auto input_1_2 = R"(roygbv)";
inline constexpr auto input_1_3 = R"(vbgyor)";
inline constexpr auto input_1_4 = R"(vvvvvv)";

inline constexpr auto expected_result_p1_1 = Result{16};
inline constexpr auto expected_result_p1_2 = Result{11};
inline constexpr auto expected_result_p1_3 = Result{30};
inline constexpr auto expected_result_p1_4 = Result{35};

inline constexpr auto input_2_1 = R"(rybryb)";
inline constexpr auto input_2_2 = R"(vrvbvg)";
inline constexpr auto input_2_3 = R"(groovyyoyo)";
inline constexpr auto input_2_4 = R"(roygbvroygbvroygbv)";

inline constexpr auto expected_result_p2_1 = Result{32};
inline constexpr auto expected_result_p2_2 = Result{33};
inline constexpr auto expected_result_p2_3 = Result{55};
inline constexpr auto expected_result_p2_4 = Result{103};

inline constexpr auto puzzle_expected_p1 = Result{3368};
inline constexpr auto puzzle_expected_p2 = Result{5629};

} // namespace tests

} // namespace aoc2026::day02
