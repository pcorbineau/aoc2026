#include <aoc2026/day05.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;
using namespace aoc2026::day05;

static_assert(part1(tests::input) == tests::expected_result_p1);
// part2 explores the whole reachable state space, which exceeds the default
// constexpr evaluation limits: it is only checked at runtime.

TEST_CASE("day05 : part1", "[day05]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day05 : part2", "[day05]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

TEST_CASE("day05 : puzzle input", "[day05][input]") {
    CHECK(part1(inputs::day05) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day05) == tests::puzzle_expected_p2);
}
