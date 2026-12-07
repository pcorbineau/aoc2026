#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day01.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc2026::day01 {

[[nodiscard]] constexpr auto parse_input(std::string_view input) -> std::vector<Result> {
    return lines(input) | to_integer<Result> | std::ranges::to<std::vector>();
}

// Product of the 3 values whose frequency ranks first according to `comparator`
[[nodiscard]] constexpr auto product_of_top_frequencies(
    std::string_view input,
    auto&&           comparator
) -> Result {
    auto data = parse_input(input);
    std::ranges::sort(data);
    auto counts = data
                | std::views::chunk_by(std::equal_to{})
                | std::views::transform([](const auto& group) {
                      return std::pair{group.front(), std::ranges::size(group)};
                  })
                | std::ranges::to<std::vector>();

    // keep only the 3 most frequent values
    constexpr isize MAX_COUNT_SORTED = 3;

    const auto begin = std::ranges::begin(counts);
    const auto end   = std::ranges::end(counts);
    std::ranges::partial_sort(
        begin,
        begin + MAX_COUNT_SORTED,
        end,
        std::forward<decltype(comparator)>(comparator),
        &std::pair<Result, usize>::second
    );
    return product(counts | std::views::take(MAX_COUNT_SORTED) | std::views::keys);
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> Result {
    return product_of_top_frequencies(input, std::ranges::greater{});
}
[[nodiscard]] constexpr auto part2(std::string_view input) -> Result {
    return product_of_top_frequencies(input, std::ranges::less{});
}

namespace tests {
inline constexpr auto input              = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";
inline constexpr auto expected_result_p1 = Result{76} * 57 * 43;
inline constexpr auto expected_result_p2 = Result{45} * 78 * 55;

inline constexpr auto puzzle_expected_p1 = Result{128108430};
inline constexpr auto puzzle_expected_p2 = Result{511511116};

} // namespace tests

} // namespace aoc2026::day01
