#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day03.hpp>
#include <aoc2026/point.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc2026::day03 {

using Location = Point<i64>;
// Displacement from one corner of a square to the next one
using Side     = Point<i64>;

enum class Rotation : u8 { GridAligned, Any };

[[nodiscard]] constexpr auto is_tree(const char c) noexcept -> bool { return c == '#'; }

// The map, one row per line, every line terminated by '\n'
struct Forest {
    std::string_view map;
    usize            width;
    usize            height;

    [[nodiscard]] constexpr auto to_location(const usize map_index) const noexcept -> Location {
        const auto i      = static_cast<i64>(map_index);
        const auto stride = static_cast<i64>(width) + 1;
        return {.x = i % stride, .y = i / stride};
    }

    [[nodiscard]] constexpr auto to_map_index(const Location& location) const noexcept -> usize {
        return (static_cast<usize>(location.y) * (width + 1)) + static_cast<usize>(location.x);
    }

    [[nodiscard]] constexpr auto has_tree(const Location& location) const -> bool {
        return location.x >= 0
           and location.y >= 0
           and std::cmp_less(location.x, width)
           and std::cmp_less(location.y, height)
           and is_tree(map.at(to_map_index(location)));
    }

    [[nodiscard]] constexpr auto trees() const -> std::vector<Location> {
        return map
             | std::views::enumerate
             | std::views::filter([](const auto& cell) { return is_tree(std::get<1>(cell)); })
             | std::views::transform([this](const auto& cell) {
                   return to_location(static_cast<usize>(std::get<0>(cell)));
               })
             | std::ranges::to<std::vector>();
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Forest {
    const auto width = index_of(input, '\n');
    return {.map = input, .width = width, .height = input.size() / (width + 1)};
}

[[nodiscard]] constexpr auto forms_square(
    const Forest&   forest,
    const Location& first_corner,
    const Side&     side
) -> bool {
    const auto second_corner = first_corner + side;
    const auto third_corner  = second_corner + quarter_turn(side);
    const auto fourth_corner = first_corner + quarter_turn(side);
    return forest.has_tree(second_corner)
       and forest.has_tree(third_corner)
       and forest.has_tree(fourth_corner);
}

// Each square has exactly one side with dx > 0 and dy >= 0, so it is counted once.
[[nodiscard]] constexpr auto count_squares_from(
    const Forest&                     forest,
    const Location&                   first_corner,
    std::ranges::forward_range auto&& next_trees,
    const Rotation                    rotation
) -> Result {
    const auto on_allowed_rows = [&](const Location& tree) {
        return rotation == Rotation::Any or tree.y == first_corner.y;
    };
    const auto closes_square = [&](const Location& second_corner) {
        const auto side = second_corner - first_corner;
        return side.x > 0 and forms_square(forest, first_corner, side);
    };
    const auto candidates
        = std::forward<decltype(next_trees)>(next_trees) | std::views::take_while(on_allowed_rows);
    return static_cast<Result>(std::ranges::count_if(candidates, closes_square));
}

[[nodiscard]] constexpr auto count_squares(
    std::string_view input,
    const Rotation   rotation
) -> Result {
    const auto forest = parse_input(input);
    // Pairing trees is much cheaper than trying every possible side from each tree.
    const auto trees  = forest.trees();

    const auto squares_from = [&](const auto& indexed_tree) {
        const auto& [i, tree] = indexed_tree;
        return count_squares_from(forest, tree, trees | std::views::drop(i + 1), rotation);
    };
    return sum(trees | std::views::enumerate | std::views::transform(squares_from));
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> Result {
    return count_squares(input, Rotation::GridAligned);
}

[[nodiscard]] constexpr auto part2(std::string_view input) -> Result {
    return count_squares(input, Rotation::Any);
}

namespace tests {
inline constexpr auto input_p1_1  = R"(#...#
.....
.....
.....
#...#
)";
inline constexpr auto input_p1_2  = R"(.#..#
.....
.....
.#..#
.....
)";
inline constexpr auto input_p1_3  = R"(.....
.....
.##..
.##..
.....
)";
inline constexpr auto input_p1_4  = R"(#.###
.##.#
##.##
.#.#.
.##.#
)";
inline constexpr auto input_p1_5  = R"(#..#
.##.
.##.
#..#
)";
inline constexpr auto input_p1_6  = R"(#...#
.....
..#.#
.....
#.#.#
)";
inline constexpr auto input_p1_7  = R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#
)";
inline constexpr auto input_p1_8  = R"(.##..
.##.#
.....
#.##.
..##.
)";
inline constexpr auto input_p1_9  = R"(#.#.#
.....
#.#.#
.....
#.#.#
)";
inline constexpr auto input_p1_10 = R"(#####
#####
#####
#####
#####
)";

inline constexpr auto expected_one_square     = Result{1};
inline constexpr auto expected_two_squares    = Result{2};
inline constexpr auto expected_five_squares   = Result{5};
inline constexpr auto expected_thirty_squares = Result{30};
inline constexpr auto expected_six_squares    = Result{6};
inline constexpr auto expected_196_squares    = Result{196};

inline constexpr auto input_p2_1 = R"(#...#
.....
.....
.....
#...#
)";
inline constexpr auto input_p2_2 = R"(.#...
....#
.....
#....
...#.
)";
inline constexpr auto input_p2_3 = R"(..#..
.....
#...#
.....
..#..
)";
inline constexpr auto input_p2_4 = R"(....#..
.......
#......
.......
......#
.......
..#....
)";
inline constexpr auto input_p2_5 = R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#
)";
inline constexpr auto input_p2_6 = R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..
)";
inline constexpr auto input_p2_7 = R"(#.###
.##.#
##.##
.#.#.
.##.#
)";
inline constexpr auto input_p2_8 = R"(#######
#######
#######
#######
#######
#######
#######
)";

inline constexpr auto puzzle_expected_p1 = Result{322};
inline constexpr auto puzzle_expected_p2 = Result{1281};
} // namespace tests

} // namespace aoc2026::day03
