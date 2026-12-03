#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day03.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc2026::day03 {

struct Location {
    i64 x;
    i64 y;
};

struct Side {
    i64 dx;
    i64 dy;
};

enum class Rotation : u8 { GridAligned, Any };

// Offset of a cell in the map string, kept distinct from grid dimensions
struct MapIndex {
    usize value;
};

constexpr auto to_location(
    const MapIndex map_index,
    const usize    width
) -> Location {
    const auto i      = static_cast<i64>(map_index.value);
    const auto stride = static_cast<i64>(width) + 1;
    return Location{.x = i % stride, .y = i / stride};
}

constexpr auto to_map_index(
    const Location& location,
    const usize     width
) -> usize {
    return (static_cast<usize>(location.y) * (width + 1)) + static_cast<usize>(location.x);
}

constexpr auto is_tree(const char c) -> bool { return c == '#'; }

constexpr auto has_tree(
    const std::string_view map,
    const Location&        location,
    const usize            width,
    const usize            height
) -> bool {
    return location.x >= 0
       and location.y >= 0
       and std::cmp_less(location.x, width)
       and std::cmp_less(location.y, height)
       and is_tree(map.at(to_map_index(location, width)));
}

constexpr auto forms_square(
    const std::string_view map,
    const Location&        first_corner,
    const Side&            side,
    const usize            width,
    const usize            height
) -> bool {
    const auto second_corner = Location{
        .x = first_corner.x + side.dx,
        .y = first_corner.y + side.dy,
    };
    const auto third_corner = Location{
        .x = second_corner.x - side.dy,
        .y = second_corner.y + side.dx,
    };
    const auto fourth_corner = Location{
        .x = first_corner.x - side.dy,
        .y = first_corner.y + side.dx,
    };
    return has_tree(map, second_corner, width, height)
       and has_tree(map, third_corner, width, height)
       and has_tree(map, fourth_corner, width, height);
}

// Each square has exactly one side with dx > 0 and dy >= 0, so it is counted once.
constexpr auto count_squares_from(
    std::string_view                  map,
    const Location&                   first_corner,
    std::ranges::forward_range auto&& next_trees,
    const usize                       width,
    const usize                       height,
    const Rotation                    rotation
) -> Result {
    const auto on_allowed_rows = [&](const Location& tree) {
        return rotation == Rotation::Any or tree.y == first_corner.y;
    };
    const auto closes_square = [&](const Location& second_corner) {
        const auto side = Side{
            .dx = second_corner.x - first_corner.x,
            .dy = second_corner.y - first_corner.y,
        };
        return side.dx > 0 and forms_square(map, first_corner, side, width, height);
    };
    const auto candidates
        = std::forward<decltype(next_trees)>(next_trees) | std::views::take_while(on_allowed_rows);
    return static_cast<Result>(std::ranges::count_if(candidates, closes_square));
}

constexpr auto count_squares(
    std::string_view map,
    const Rotation   rotation
) -> Result {
    const auto width  = index_of(map, '\n');
    const auto height = map.size() / (width + 1);
    // Pairing trees is much cheaper than trying every possible side from each tree.
    const auto trees
        = map
        | std::views::enumerate
        | std::views::filter([](const auto& cell) { return is_tree(std::get<1>(cell)); })
        | std::views::transform([&](const auto& cell) {
              return to_location(MapIndex{static_cast<usize>(std::get<0>(cell))}, width);
          })
        | std::ranges::to<std::vector>();

    const auto squares_from = [&](const auto& indexed_tree) {
        const auto& [i, tree] = indexed_tree;
        return count_squares_from(
            map,
            tree,
            trees | std::views::drop(i + 1),
            width,
            height,
            rotation
        );
    };
    return sum(trees | std::views::enumerate | std::views::transform(squares_from));
}

constexpr auto part1(std::string_view input) -> Result {
    return count_squares(input, Rotation::GridAligned);
}

constexpr auto part2(std::string_view input) -> Result {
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

static_assert(part1(input_p1_1) == expected_one_square);
static_assert(part1(input_p1_2) == expected_one_square);
static_assert(part1(input_p1_3) == expected_one_square);
static_assert(part1(input_p1_4) == expected_one_square);
static_assert(part1(input_p1_5) == expected_two_squares);
static_assert(part1(input_p1_6) == expected_two_squares);
static_assert(part1(input_p1_7) == expected_two_squares);
static_assert(part1(input_p1_8) == expected_two_squares);
static_assert(part1(input_p1_9) == expected_five_squares);
static_assert(part1(input_p1_10) == expected_thirty_squares);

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
static_assert(part2(input_p2_1) == expected_one_square);
static_assert(part2(input_p2_2) == expected_one_square);
static_assert(part2(input_p2_3) == expected_one_square);
static_assert(part2(input_p2_4) == expected_one_square);
static_assert(part2(input_p2_5) == expected_six_squares);
static_assert(part2(input_p2_6) == expected_six_squares);
static_assert(part2(input_p2_7) == expected_five_squares);
static_assert(part2(input_p2_8) == expected_196_squares);

inline constexpr auto puzzle_expected_p1 = Result{322};
inline constexpr auto puzzle_expected_p2 = Result{1281};
#ifdef AOC2026_PUZZLE_STATIC_ASSERT
static_assert(part1(inputs::day03) == puzzle_expected_p1);
static_assert(part2(inputs::day03) == puzzle_expected_p2);
#endif
} // namespace tests

} // namespace aoc2026::day03
