#include <aoc2026/day07.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;
using namespace aoc2026::day07;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input_p2) == tests::expected_result_p2);

static_assert(parse_signed("+17") == 17);
static_assert(parse_signed("-161") == -161);
static_assert(round_to_i32(2.5) == 3);
static_assert(round_to_i32(-2.5) == -3);
static_assert(round_to_i32(-0.4) == 0);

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
    // G and H only depend on each other, so neither can be located
    CHECK(solve("G", instructions) == Point<i32>{});
    CHECK(solve("UNKNOWN", instructions) == Point<i32>{});
}

TEST_CASE("day07 : parse_line edge cases", "[day07]") {
    CHECK(
        parse_line("G is +0,-0 from H")
        == Instruction{
            .id       = "G",
            .location = OffsetLocation{.reference_id = "H", .offset = Point<i32>{.x = 0, .y = 0}},
    }
    );
    CHECK(
        parse_line("A is at 1,2\r")
        == Instruction{.id = "A", .location = ExactLocation{.location = Point<i32>{.x = 1, .y = 2}}}
    );
    CHECK(parse_line("not an instruction") == Instruction{});
    CHECK(parse_line("A is somewhere") == Instruction{});
}

TEST_CASE("day07 : half-integer midpoints", "[day07]") {
    // C is at (0.5, -1.5), so D is at (1.5, -0.5) and rounds away from zero
    const auto instructions = parse_instructions(R"(A is at 0,0
B is at 1,-3
C is between A and B
D is +1,+1 from C
)");
    CHECK(solve("D", instructions) == Point<i32>{.x = 2, .y = -1});
}

TEST_CASE("day07 : part2", "[day07]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

TEST_CASE("day07 : puzzle input", "[day07][input]") {
    CHECK(part1(inputs::day07) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day07) == tests::puzzle_expected_p2);
}
