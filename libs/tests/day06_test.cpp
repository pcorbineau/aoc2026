#include <aoc2026/day06.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;
using namespace aoc2026::day06;

namespace Catch {
template <>
struct StringMaker<WireList> {
    static auto convert(const WireList& wire_list) -> std::string {
        std::string result = "WireList{light="
                           + std::to_string(wire_list.light)
                           + ", neighbor_count="
                           + std::to_string(wire_list.neighbor_count)
                           + ", neighbors={";
        for (usize i = 0; i < wire_list.neighbor_count; ++i) {
            if (i != 0) { result += ", "; }
            result += std::to_string(wire_list.neighbors.at(i));
        }
        result += "}}";
        return result;
    }
};

template <>
struct StringMaker<Coordinates> {
    static auto convert(const Coordinates& coordinates) -> std::string {
        return std::format("{},{}", coordinates.x, coordinates.y);
    }
};
} // namespace Catch

// static_assert(part1(tests::input) == tests::expected_result_p1);
TEST_CASE("day06 : parse_wire_list", "[day06]") {
    CHECK(
        parse_wire_list("7-8")
        == WireList{
            .light          = 7,
            .neighbor_count = 1,
            .neighbors{8, 0, 0, 0}
    }
    );

    CHECK(
        parse_wire_list("6-9,8")
        == WireList{
            .light          = 6,
            .neighbor_count = 2,
            .neighbors{9, 8, 0, 0}
    }
    );

    CHECK(
        parse_wire_list("5-7,6,2")
        == WireList{
            .light          = 5,
            .neighbor_count = 3,
            .neighbors{7, 6, 2, 0}
    }
    );
}

TEST_CASE("day06 : part1", "[day06]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

TEST_CASE("day06 : part2 example", "[day06]") {
    const auto position
        = locate_light(tests::input, tests::example_target_light, tests::example_orientation_pins);
    REQUIRE(position.has_value());
    CHECK(*position == tests::example_expected_position);
}

TEST_CASE("day06 : puzzle input", "[day06][input]") {
    CHECK(part1(inputs::day06) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day06) == tests::puzzle_expected_p2);
}
