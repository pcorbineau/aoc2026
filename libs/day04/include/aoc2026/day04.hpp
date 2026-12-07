#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day04.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc2026::day04 {

inline constexpr auto illegible = '?';

// Positions with the same index % length must share one known color
template <std::ranges::forward_range R>
[[nodiscard]] constexpr auto is_printable_with(
    const R&    barcode,
    const usize length
) -> bool {
    using Difference = std::ranges::range_difference_t<R>;
    return std::ranges::all_of(std::views::iota(usize{0}, length), [&](const usize offset) {
        auto known = barcode
                   | std::views::drop(static_cast<Difference>(offset))
                   | std::views::stride(static_cast<Difference>(length))
                   | std::views::filter([](const char c) { return c != illegible; });
        return std::ranges::adjacent_find(known, std::not_equal_to{}) == std::ranges::end(known);
    });
}

template <std::ranges::forward_range R>
[[nodiscard]] constexpr auto fewest_instructions(const R& barcode) -> Result {
    const auto size = static_cast<usize>(std::ranges::distance(barcode));
    if (size == 0) { return 0; }
    return static_cast<Result>(
        *std::ranges::find_if(std::views::iota(usize{1}, size + 1), [&](const usize length) {
            return is_printable_with(barcode, length);
        })
    );
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform([](const std::string_view barcode) {
                   return fewest_instructions(barcode);
               }));
}

[[nodiscard]] constexpr auto part2(std::string_view input) -> Result {
    auto barcode = std::string{input};
    std::erase(barcode, '\n');
    return fewest_instructions(barcode);
}

namespace tests {
inline constexpr std::string_view input_p1_1 = R"(rgbrgbrgbr)";
inline constexpr std::string_view input_p1_2 = R"(?rv)";
inline constexpr std::string_view input_p1_3 = R"(o??v???y)";
inline constexpr std::string_view input_p1_4 = R"(??bg?v??)";
inline constexpr std::string_view input_p1_5 = R"(??b?????)";
inline constexpr std::string_view input_p1_6 = R"(???)";

inline constexpr auto expected_result_p1_1 = Result{3};
inline constexpr auto expected_result_p1_2 = Result{2};
inline constexpr auto expected_result_p1_3 = Result{5};
inline constexpr auto expected_result_p1_4 = Result{4};
inline constexpr auto expected_result_p1_5 = Result{1};
inline constexpr auto expected_result_p1_6 = Result{1};

inline constexpr auto input    = R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
)";
inline constexpr auto input_p2 = R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r
)";

inline constexpr auto expected_result_p1 = Result{16};
inline constexpr auto expected_result_p2 = Result{16};

inline constexpr auto puzzle_expected_p1 = Result{8039};
inline constexpr auto puzzle_expected_p2 = Result{1765};

} // namespace tests

} // namespace aoc2026::day04
