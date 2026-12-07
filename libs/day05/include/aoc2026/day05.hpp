#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/graph.hpp>
#include <aoc2026/inputs/day05.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc2026::day05 {

enum class Operation : u8 { Add, Mul, Div, Replace, Octal, Bksp, Nop };

struct Instruction {
    Operation op;
    u8        value{}; // operand, or the digit to look for in Replace
    u8        to{};    // replacement digit for Replace
};

inline constexpr auto max_screen_value   = Result{9999};
inline constexpr auto screen_state_count = static_cast<usize>(max_screen_value) + 1;

[[nodiscard]] constexpr auto replace_digits(
    const Result       value,
    const Instruction& replace
) noexcept -> Result {
    // The screen is at most four digits wide. Leading zeros are not part of
    // the displayed number, so they must not be replaced (e.g. replacing 0 in
    // 0 must leave a single 0): only the displayed places are visited.
    constexpr auto places    = std::array<Result, 4>{1000, 100, 10, 1};
    const auto     displayed = [value](const Result place) { return place <= value or place == 1; };
    return std::ranges::fold_left(
        places | std::views::filter(displayed),
        Result{0},
        [&](const Result replaced, const Result place) {
            const auto digit = static_cast<u8>((value / place) % 10);
            return (replaced * 10) + (digit == replace.value ? replace.to : digit);
        }
    );
}

// Interpret the octal digits of `value` as a decimal number (99 -> 143).
// Five octal digits cover every value the four-digit screen can hold.
[[nodiscard]] constexpr auto as_octal_display(Result value) noexcept -> Result {
    return (((value / 4096) % 8) * 10000)
         + (((value / 512) % 8) * 1000)
         + (((value / 64) % 8) * 100)
         + (((value / 8) % 8) * 10)
         + (value % 8);
}

using OperationFunction = Result (*)(
    Result,
    const Instruction&
);

// Dispatch table indexed by Operation, so applying a button is one lookup
// instead of a switch. The order must match the Operation enum.
inline constexpr std::array<OperationFunction, 7> operation_functions = {
    [](const Result value, const Instruction& instruction) constexpr -> Result {
        return (value * 10) + instruction.value;
    },
    [](const Result value, const Instruction& instruction) constexpr -> Result {
        return value * instruction.value;
    },
    [](const Result value, const Instruction& instruction) constexpr -> Result {
        return value / instruction.value;
    },
    [](const Result value, const Instruction& instruction) constexpr -> Result {
        return replace_digits(value, instruction);
    },
    [](const Result value, const Instruction& /*unused*/) constexpr -> Result {
        return as_octal_display(value);
    },
    [](const Result value, const Instruction& /*unused*/) constexpr -> Result {
        return value / 10;
    },
    [](const Result value, const Instruction& /*unused*/) constexpr -> Result { return value; },
};

inline constexpr auto max_button_press = 3;

using ButtonList = std::vector<Instruction>;

[[nodiscard]] constexpr auto parse_button(std::string_view button) -> Instruction {
    button = strip(button);
    if (button.starts_with("[*")) {
        return Instruction{
            .op    = Operation::Mul,
            .value = parse_integer<u8>(button.substr(2, button.size() - 3)),
        };
    } else if (button.starts_with("[/")) {
        return Instruction{
            .op    = Operation::Div,
            .value = parse_integer<u8>(button.substr(2, button.size() - 3)),
        };
    } else if (button.starts_with('[') && button.ends_with(']')) {
        const auto content = button.substr(1, button.size() - 2);
        if (content == "oct") {
            return Instruction{.op = Operation::Octal};
        } else if (content == "bksp") {
            return Instruction{.op = Operation::Bksp};
        } else if (const auto arrow = content.find("->"); arrow != std::string_view::npos) {
            return Instruction{
                .op    = Operation::Replace,
                .value = parse_integer<u8>(content.substr(0, arrow)),
                .to    = parse_integer<u8>(content.substr(arrow + 2)),
            };
        } else {
            return Instruction{
                .op    = Operation::Add,
                .value = parse_integer<u8>(content),
            };
        }
    }
    return Instruction{.op = Operation::Nop};
}

[[nodiscard]] constexpr auto parse_input(std::string_view input) -> ButtonList {
    return split(input, ' ')
         | std::views::transform(parse_button)
         // Nop means "no press". Keeping it as a button would duplicate sequences,
         // because the empty sequence already represents doing nothing.
         | std::views::filter([](const Instruction& instruction) {
               return instruction.op != Operation::Nop;
           })
         | std::ranges::to<ButtonList>();
}

// Apply one button. A press that would overflow the four-digit screen is ignored.
[[nodiscard]] constexpr auto apply_button(
    Result             value,
    const Instruction& button
) -> Result {
    const auto index = static_cast<usize>(std::to_underlying(button.op));
    const auto next  = operation_functions.at(index)(value, button);
    return next > max_screen_value ? value : next;
}

// Sum every distinct value reachable from 0.
// A missing press limit means "keep pressing forever".
//
// A breadth-first search expands each reachable value exactly once, which is
// better than repeatedly re-applying the buttons to values seen in earlier
// rounds.
[[nodiscard]] constexpr auto sum_reachable(
    const ButtonList&        buttons,
    const std::optional<i32> max_presses
) -> Result {
    const auto next_values = [&buttons](const usize value) {
        return buttons | std::views::transform([value](const Instruction& button) {
                   return apply_button(static_cast<Result>(value), button);
               });
    };
    const auto presses = bfs_distances(screen_state_count, next_values, 0, max_presses);
    return sum(
        std::views::iota(Result{0}, static_cast<Result>(screen_state_count))
        | std::views::filter([&presses](const Result value) {
              return presses.at(static_cast<usize>(value)) != unreached;
          })
    );
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> Result {
    return sum_reachable(parse_input(input), max_button_press);
}
[[nodiscard]] constexpr auto part2(std::string_view input) -> Result {
    return sum_reachable(parse_input(input), std::nullopt);
}

namespace tests {
inline constexpr auto input              = R"([9] [*9] [/2] [1->9] [oct] [bksp]
)";
inline constexpr auto expected_result_p1 = Result{4268};
inline constexpr auto expected_result_p2 = Result{35332647};

inline constexpr auto puzzle_expected_p1 = Result{24342};
inline constexpr auto puzzle_expected_p2 = Result{38080805};

} // namespace tests

} // namespace aoc2026::day05
