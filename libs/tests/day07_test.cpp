#include <aoc2026/day07.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;
using namespace aoc2026::day07;

static_assert(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day07 : parse_line", "[day07]") {
    CHECK(
        parse_line(tests::line_1)
        == Instruction{
            .id       = "A",
            .location = ExactLocation{.location = Point<i32>{.x = 10606, .y = 13707}},
        }
    );
    CHECK(
        parse_line(tests::line_2)
        == Instruction{
            .id       = "B",
            .location = OffsetLocation{
                                       .reference_id = "A",
                                       .offset       = Point<i32>{.x = 17, .y = -161},
                                       },
    }
    );
    CHECK(
        parse_line(tests::line_6)
        == Instruction{
            .id       = "SHOVEL",
            .location = BetweenLocation{.id1 = "F", .id2 = "C"},
    }
    );
    CHECK(
        parse_line(tests::line_8)
        == Instruction{
            .id       = "D",
            .location = BetweenLocation{.id1 = "E", .id2 = "B"},
    }
    );
}

TEST_CASE("day07 : part1", "[day07]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

TEST_CASE("day07 : solve", "[day07]") {
    const auto instructions = parse_instructions(tests::input);
    CHECK(solve("SHOVEL", instructions) == tests::expected_result_p1);
    CHECK(solve("B", instructions) == Point<i32>{.x = 10623, .y = 13546});
}

TEST_CASE("day07 : puzzle input", "[day07][input]") {
    CHECK(part1(inputs::day07) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day07) == tests::puzzle_expected_p2);
}
