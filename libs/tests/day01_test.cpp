#include <aoc2026/day01.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;
using namespace aoc2026::day01;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day01 : parse input", "[day01]") {
    // NOLINTBEGIN(readability-trailing-comma): kept compact on two lines
    auto expected = std::vector<Result>{57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43,
                                        76, 43, 78, 57, 45, 57, 76, 43, 43, 76};
    // NOLINTEND(readability-trailing-comma)
    CHECK(parse_input(tests::input) == expected);
}
TEST_CASE("day01 : part1", "[day01]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day01 : part2", "[day01]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

TEST_CASE("day01 : puzzle input", "[day01][input]") {
    CHECK(part1(inputs::day01) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day01) == tests::puzzle_expected_p2);
}
