#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day08.hpp>

#include <algorithm>
#include <numeric>
#include <string_view>
#include <vector>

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

constexpr auto algorithm_step(
    const std::string_view input,
    const usize            step
) -> std::string {
    std::string result{input};
    const auto  len    = step;
    auto        substr = result.substr(step - 1, len);
    std::ranges::reverse(substr);
    result += substr;
    return result;
}

constexpr auto algorithm(const Password& password) -> std::string {
    const auto  minimal_len = password.start + password.length;
    std::string output{password.seed};
    for (usize step = 1; output.length() < minimal_len; ++step) {
        output = algorithm_step(output, step);
    }
    return output.substr(password.start - 1, password.length);
}

// Resolves characters without building the string: each step k appends
// reverse(output[k-1, k-1+len)), so any position maps back to an earlier one
// until it lands in the seed.
class LazyOutput {
  public:
    constexpr explicit LazyOutput(std::string_view seed) : seed_{seed} {
        // Simulate the first steps exactly (appended length may be clamped);
        // once length >= 2k - 1 every later step appends exactly k chars.
        usize length = seed.size();
        lengths_.push_back(length); // lengths_[k] = length after step k
        for (usize step = 1;; ++step) {
            if (length >= (2 * step) - 1 && step > 1) { break; }
            length += std::min(step, length - (step - 1));
            lengths_.push_back(length);
        }
    }

    [[nodiscard]] constexpr auto at(usize pos) const -> char {
        while (pos >= seed_.size()) {
            const auto step   = step_containing(pos);
            const auto before = length_after(step - 1);
            const auto len    = length_after(step) - before;
            pos               = (step - 1) + (len - 1 - (pos - before));
        }
        return seed_.at(pos);
    }

  private:
    [[nodiscard]] constexpr auto length_after(usize step) const -> usize {
        const auto m = lengths_.size() - 1;
        if (step <= m) { return lengths_.at(step); }
        return lengths_.back() + (step * (step + 1) / 2) - (m * (m + 1) / 2);
    }

    // Smallest step whose resulting length exceeds pos.
    [[nodiscard]] constexpr auto step_containing(usize pos) const -> usize {
        usize lo = 1;
        usize hi = 1;
        while (length_after(hi) <= pos) { hi *= 2; }
        while (lo < hi) {
            const auto mid = std::midpoint(lo, hi);
            if (length_after(mid) > pos) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }

    std::string_view   seed_;
    std::vector<usize> lengths_;
};

constexpr auto fast_algorithm(const Password& password) -> std::string {
    const LazyOutput output{password.seed};
    std::string      result;
    for (usize i = 0; i < password.length; ++i) { result += output.at(password.start - 1 + i); }
    return result;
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
