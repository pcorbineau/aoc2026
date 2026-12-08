#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day08.hpp>

#include <algorithm>
#include <bit>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc2026::day08 {

struct Password {
    std::string_view seed;
    usize            start;
    usize            length;
};
// Returns the value part of a "Key: value" line.
constexpr auto parse_line(std::string_view line) -> std::string_view {
    const auto colon = line.find(':');
    return strip(colon == std::string_view::npos ? line : line.substr(colon + 1));
}

constexpr auto parse_input(std::string_view input) -> Password {
    auto       rows  = lines(input);
    auto       it    = std::ranges::begin(rows);
    const auto seed  = parse_line(*it++);
    const auto start = parse_integer<usize>(parse_line(*it++));
    const auto len   = parse_integer<usize>(parse_line(*it));
    return Password{.seed = seed, .start = start, .length = len};
}

// Each step k appends reverse(output[k-1, 2k-1)). With a seed of n >= 2
// characters no step is ever clamped, so the length after step k is n + k(k+1)/2
// and any position maps back to an earlier one until it lands in the seed.
class LazyOutput {
  public:
    constexpr explicit LazyOutput(std::string_view seed) : seed_{seed} {}

    [[nodiscard]] constexpr auto at(usize pos) const -> char {
        // A 1-character seed only ever repeats itself.
        if (seed_.size() == 1) { return seed_.front(); }
        // Each map-back shrinks pos to about sqrt(2 * pos): 64 rounds is far
        // more than any usize needs, and positions in the seed stay put.
        constexpr usize max_rounds = 64;
        const auto      source     = std::ranges::fold_left(
            std::views::iota(usize{0}, max_rounds),
            pos,
            [this](const usize p, usize /*round*/) { return p < seed_.size() ? p : map_back(p); }
        );
        return seed_.at(source);
    }

  private:
    [[nodiscard]] constexpr auto length_after(usize step) const -> usize {
        return seed_.size() + (step * (step + 1) / 2);
    }

    // Smallest step whose resulting length exceeds pos.
    [[nodiscard]] constexpr auto step_containing(usize pos) const -> usize {
        // step^2 / 2 > pos once step > sqrt(2 * pos): stays far from overflow.
        const auto shift = (static_cast<usize>(std::bit_width(pos)) / 2) + 1;
        const auto upper = usize{1} << shift;
        return *std::ranges::partition_point(
            std::views::iota(usize{1}, upper + 1),
            [this, pos](const usize step) { return length_after(step) <= pos; }
        );
    }

    // Position this character was copied from (always earlier).
    [[nodiscard]] constexpr auto map_back(usize pos) const -> usize {
        const auto step   = step_containing(pos);
        const auto before = length_after(step - 1);
        return (step - 1) + (step - 1 - (pos - before));
    }

    std::string_view seed_;
};

constexpr auto fast_algorithm(const Password& password) -> std::string {
    const LazyOutput output{password.seed};
    const auto       first = password.start - 1;
    return std::views::iota(first, first + password.length)
         | std::views::transform([&output](const usize pos) { return output.at(pos); })
         | std::ranges::to<std::string>();
}

constexpr auto part1(std::string_view input) -> std::string {
    const auto password = parse_input(input);
    return fast_algorithm(password);
}
constexpr auto part2(std::string_view input) -> std::string {
    auto password   = parse_input(input);
    password.start += 100'000'000'000'000;
    return fast_algorithm(password);
}

namespace tests {
inline constexpr auto input              = R"(Seed: abcde
Password start: 60
Password length: 8
)";
inline constexpr auto expected_result_p1 = "dceacbed";
inline constexpr auto expected_result_p2 = "edebcaac";

// Uncomment once the puzzle answers are known
inline constexpr auto puzzle_expected_p1 = "vgqwghpqwmbhpqvq";
inline constexpr auto puzzle_expected_p2 = "mbqpqvgmbhpwqvgm";

} // namespace tests

} // namespace aoc2026::day08
