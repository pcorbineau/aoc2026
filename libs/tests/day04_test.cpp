#include <aoc2026/day04.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;
using namespace aoc2026::day04;

static_assert(fewest_instructions(tests::input_p1_1) == tests::expected_result_p1_1);
static_assert(fewest_instructions(tests::input_p1_2) == tests::expected_result_p1_2);
static_assert(fewest_instructions(tests::input_p1_3) == tests::expected_result_p1_3);
static_assert(fewest_instructions(tests::input_p1_4) == tests::expected_result_p1_4);
static_assert(fewest_instructions(tests::input_p1_5) == tests::expected_result_p1_5);
static_assert(fewest_instructions(tests::input_p1_6) == tests::expected_result_p1_6);
static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day04 : fewest instructions per barcode", "[day04]") {
    CHECK(fewest_instructions(tests::input_p1_1) == tests::expected_result_p1_1);
    CHECK(fewest_instructions(tests::input_p1_2) == tests::expected_result_p1_2);
    CHECK(fewest_instructions(tests::input_p1_3) == tests::expected_result_p1_3);
    CHECK(fewest_instructions(tests::input_p1_4) == tests::expected_result_p1_4);
    CHECK(fewest_instructions(tests::input_p1_5) == tests::expected_result_p1_5);
    CHECK(fewest_instructions(tests::input_p1_6) == tests::expected_result_p1_6);
}
TEST_CASE("day04 : part1", "[day04]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day04 : part2", "[day04]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

TEST_CASE("day04 : puzzle input", "[day04][input]") {
    CHECK(part1(inputs::day04) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day04) == tests::puzzle_expected_p2);
}
