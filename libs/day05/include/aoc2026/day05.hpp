#pragma once
#include <aoc2026/core.hpp>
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

constexpr auto parse_number(std::string_view digits) -> u8 {
    return static_cast<u8>(
        std::ranges::fold_left(digits, Result{0}, [](const Result value, const char digit) {
            return (value * 10) + (digit - '0');
        })
    );
}

constexpr auto replace_digits(
    Result             value,
    const Instruction& replace
) -> Result {
    auto       replaced = Result{0};
    auto       started  = false;
    // The screen is at most four digits wide, so the places are unrolled.
    const auto step     = [&](const Result place) {
        auto digit = static_cast<u8>((value / place) % 10);
        // Leading zeros are not part of the displayed number, so they must not
        // be replaced (e.g. replacing 0 in 0 must leave a single 0).
        if (started || digit != 0 || place == 1) {
            started  = true;
            digit    = digit == replace.value ? replace.to : digit;
            replaced = (replaced * 10) + digit;
        }
    };
    step(1000);
    step(100);
    step(10);
    step(1);
    return replaced;
}

// Interpret the octal digits of `value` as a decimal number (99 -> 143).
// Five octal digits cover every value the four-digit screen can hold.
constexpr auto as_octal_display(Result value) -> Result {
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

constexpr auto parse_button(std::string_view button) -> Instruction {
    button = strip(button);
    if (button.starts_with("[*")) {
        return Instruction{
            .op    = Operation::Mul,
            .value = parse_number(button.substr(2, button.size() - 3)),
        };
    } else if (button.starts_with("[/")) {
        return Instruction{
            .op    = Operation::Div,
            .value = parse_number(button.substr(2, button.size() - 3)),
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
                .value = parse_number(content.substr(0, arrow)),
                .to    = parse_number(content.substr(arrow + 2)),
            };
        } else {
            return Instruction{
                .op    = Operation::Add,
                .value = parse_number(content),
            };
        }
    }
    return Instruction{.op = Operation::Nop};
}

constexpr auto parse_input(std::string_view input) -> ButtonList {
    return input
         | std::views::split(' ')
         | std::views::filter([](const auto& button) { return !button.empty(); })
         | std::views::transform([](const auto& button) {
               return parse_button(
                   std::string_view(&*button.begin(), std::ranges::distance(button))
               );
           })
         // Nop means "no press". Keeping it as a button would duplicate sequences,
         // because the empty sequence already represents doing nothing.
         | std::views::filter([](const Instruction& instruction) {
               return instruction.op != Operation::Nop;
           })
         | std::ranges::to<ButtonList>();
}

inline constexpr auto max_screen_value   = Result{9999};
inline constexpr auto screen_state_count = static_cast<usize>(max_screen_value) + 1;

// Apply one button. A press that would overflow the four-digit screen is ignored.
constexpr auto apply_button(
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
// rounds. The queue is a fixed array because there are at most 10,000 values.
constexpr auto sum_reachable(
    const ButtonList&  buttons,
    std::optional<int> max_presses
) -> Result {
    std::array<bool, screen_state_count>   visited{};
    std::array<Result, screen_state_count> queue{};
    std::array<int, screen_state_count>    presses{};

    auto head = usize{0};
    auto tail = usize{0};

    visited.at(0)    = true;
    queue.at(tail++) = Result{0};

    // One queue entry per reachable value. Returning true stops the search
    // once every queued value has been expanded.
    const auto drain = [&](const usize /*unused*/) {
        if (head == tail) { return true; }

        const auto value = queue.at(head++);
        const auto depth = presses.at(static_cast<usize>(value));
        if (max_presses.has_value() && depth >= *max_presses) { return false; }

        std::ranges::for_each(buttons, [&](const Instruction& button) {
            const auto next  = apply_button(value, button);
            const auto index = static_cast<usize>(next);
            if (!visited.at(index)) {
                visited.at(index) = true;
                presses.at(index) = depth + 1;
                queue.at(tail++)  = next;
            }
        });
        return false;
    };

    [[maybe_unused]] const auto drained = std::ranges::any_of(std::views::iota(usize{0}), drain);

    return sum(
        std::views::iota(usize{0}, screen_state_count)
        | std::views::filter([&](const usize value) { return visited.at(value); })
        | std::views::transform([](const usize value) { return static_cast<Result>(value); })
    );
}

constexpr auto part1(std::string_view input) -> Result {
    return sum_reachable(parse_input(input), max_button_press);
}
constexpr auto part2(std::string_view input) -> Result {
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
