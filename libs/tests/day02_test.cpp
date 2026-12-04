#include <aoc2026/day02.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;
using namespace aoc2026::day02;

static_assert(part1(tests::input_1_1) == tests::expected_result_p1_1);
static_assert(part1(tests::input_1_2) == tests::expected_result_p1_2);
static_assert(part1(tests::input_1_3) == tests::expected_result_p1_3);
static_assert(part1(tests::input_1_4) == tests::expected_result_p1_4);
static_assert(part2(tests::input_2_1) == tests::expected_result_p2_1);
static_assert(part2(tests::input_2_2) == tests::expected_result_p2_2);
static_assert(part2(tests::input_2_3) == tests::expected_result_p2_3);
static_assert(part2(tests::input_2_4) == tests::expected_result_p2_4);

TEST_CASE("day02 : part1", "[day02]") {
    CHECK(part1(tests::input_1_1) == tests::expected_result_p1_1);
    CHECK(part1(tests::input_1_2) == tests::expected_result_p1_2);
    CHECK(part1(tests::input_1_3) == tests::expected_result_p1_3);
    CHECK(part1(tests::input_1_4) == tests::expected_result_p1_4);

    CHECK(part1("vobbov\n") == 23);
}
TEST_CASE("day02 : part2", "[day02]") {
    CHECK(part2(tests::input_2_1) == tests::expected_result_p2_1);
    CHECK(part2(tests::input_2_2) == tests::expected_result_p2_2);
    CHECK(part2(tests::input_2_3) == tests::expected_result_p2_3);
    CHECK(part2(tests::input_2_4) == tests::expected_result_p2_4);
}

TEST_CASE("day02 : puzzle input", "[day02][input]") {
    CHECK(part1(inputs::day02) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day02) == tests::puzzle_expected_p2);
}
