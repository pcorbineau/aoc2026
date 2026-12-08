#include "runner.hpp"

#include <print>

AOC_DAY(1, day01)
AOC_DAY(2, day02)
AOC_DAY(3, day03)
AOC_DAY(4, day04)
AOC_DAY(5, day05)
AOC_DAY(6, day06)
AOC_DAY(7, day07)
AOC_DAY(8, day08)

// NOLINTNEXTLINE(bugprone-exception-escape): an uncaught exception aborting is fine here
auto main(
    const int         argc,
    const char* const argv[]
) -> int {
    const auto day = parse_args({argv, static_cast<aoc2026::usize>(argc)});
    if (!day) {
        std::println("{}", describe(day.error()));
        return 1;
    }
    std::println("Running day {}", *day);

    const auto input = loading_input_file(*day);
    if (!input) {
        std::println("{}", describe(input.error()));
        return 1;
    }

    const auto& solve = solvers<>.at(static_cast<aoc2026::usize>(*day - 1));
    std::println("Part 1: {}", solve(Part::One, *input));
    std::println("Part 2: {}", solve(Part::Two, *input));

    return 0;
}
