#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day06.hpp>

#include <algorithm>
#include <array>
#include <format>
#include <limits>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc2026::day06 {

// The manual describes an undirected graph shaped like a square grid. Each line
// lists one light and some of its neighbours; the union of all lines gives
// every wire. Part 1 asks for the light in the middle of that grid, and part 2
// asks where a specific light ends up once the grid is oriented.

inline constexpr auto max_neighbors = 4;

using NeighborIds = std::array<u16, max_neighbors>;

// One non-empty line of the manual: the light ID before the dash, followed by
// every light directly wired to it.
struct WireList {
    u16            light;
    u8             neighbor_count;
    NeighborIds    neighbors;
    constexpr auto operator<=>(const WireList&) const = default;
};

constexpr auto parse_wire_list(std::string_view line) -> WireList {
    const auto* const dash       = std::ranges::find(line, '-');
    const auto        light_text = std::string_view{std::ranges::begin(line), dash};

    auto wire_list = WireList{};
    std::from_chars(
        std::to_address(std::ranges::begin(light_text)),
        std::to_address(std::ranges::end(light_text)),
        wire_list.light
    );

    const auto neighbors_text = std::string_view{std::ranges::next(dash), std::ranges::end(line)};
    for (const auto& neighbor_text : neighbors_text | std::views::split(',')) {
        if (wire_list.neighbor_count >= max_neighbors) { break; }

        const auto neighbor
            = std::string_view{std::ranges::begin(neighbor_text), std::ranges::end(neighbor_text)};
        std::from_chars(
            std::to_address(std::ranges::begin(neighbor)),
            std::to_address(std::ranges::end(neighbor)),
            wire_list.neighbors.at(wire_list.neighbor_count)
        );
        ++wire_list.neighbor_count;
    }
    return wire_list;
}

// All wire lists plus the largest ID, which is used to size the graph tables.
struct Manual {
    std::vector<WireList> wire_lists;
    u16                   max_light_id;
};

constexpr auto parse_manual(std::string_view input) -> Manual {
    auto manual       = Manual{};
    auto max_light_id = u16{0};

    for (const auto& line_range : input | split_lines | remove_empty_lines) {
        const auto wire_list = parse_wire_list(
            std::string_view{std::ranges::begin(line_range), std::ranges::end(line_range)}
        );

        max_light_id = std::ranges::max(max_light_id, wire_list.light);
        for (usize i = 0; i < wire_list.neighbor_count; ++i) {
            max_light_id = std::ranges::max(max_light_id, wire_list.neighbors.at(i));
        }
        manual.wire_lists.push_back(wire_list);
    }

    manual.max_light_id = max_light_id;
    return manual;
}

struct GridGraph {
    // Indexed by light ID. IDs that never appear in the manual stay empty.
    std::vector<std::vector<u16>> neighbors_by_light;
    // Light IDs are not necessarily contiguous, so this marks the ones present.
    std::vector<u8>               light_present;
};

constexpr auto build_grid_graph(const Manual& manual) -> GridGraph {
    const auto light_count = static_cast<usize>(manual.max_light_id) + 1;
    auto       graph       = GridGraph{};
    graph.neighbors_by_light.resize(light_count);
    graph.light_present.resize(light_count, 0);

    for (const auto& wire_list : manual.wire_lists) {
        graph.light_present.at(wire_list.light) = 1;
        for (usize i = 0; i < wire_list.neighbor_count; ++i) {
            const auto neighbor              = wire_list.neighbors.at(i);
            graph.light_present.at(neighbor) = 1;

            // Connections are undirected: add the wire in both directions. The
            // find checks keep the degree correct if an edge is listed twice.
            auto& source_neighbors = graph.neighbors_by_light.at(wire_list.light);
            if (std::ranges::find(source_neighbors, neighbor) == source_neighbors.end()) {
                source_neighbors.push_back(neighbor);
            }
            auto& target_neighbors = graph.neighbors_by_light.at(neighbor);
            if (std::ranges::find(target_neighbors, wire_list.light) == target_neighbors.end()) {
                target_neighbors.push_back(wire_list.light);
            }
        }
    }
    return graph;
}

// Fills `distances` with the number of wires between `source` and every light.
// Returns the greatest distance found, i.e. the source's eccentricity.
constexpr auto breadth_first_distances(
    const GridGraph&  graph,
    u16               source,
    std::vector<i32>& distances,
    std::vector<u16>& queue
) -> i32 {
    std::ranges::fill(distances, -1);
    queue.clear();
    distances.at(source) = 0;
    queue.push_back(source);

    auto greatest_distance = i32{0};
    for (usize head = 0; head < queue.size(); ++head) {
        const auto light  = queue.at(head);
        greatest_distance = std::ranges::max(greatest_distance, distances.at(light));
        for (const auto neighbor : graph.neighbors_by_light.at(light)) {
            if (distances.at(neighbor) == -1) {
                distances.at(neighbor) = distances.at(light) + 1;
                queue.push_back(neighbor);
            }
        }
    }
    return greatest_distance;
}

// In an odd-sized square grid the middle light is the graph centre: the unique
// light whose greatest distance to any other light is as small as possible.
constexpr auto find_middle_light(const GridGraph& graph) -> u16 {
    auto distances = std::vector<i32>(graph.neighbors_by_light.size(), -1);
    auto queue     = std::vector<u16>{};

    auto middle_light          = u16{0};
    auto smallest_eccentricity = std::numeric_limits<i32>::max();

    for (usize light = 0; light < graph.neighbors_by_light.size(); ++light) {
        if (graph.light_present.at(light) == 0) { continue; }

        const auto eccentricity
            = breadth_first_distances(graph, static_cast<u16>(light), distances, queue);
        if (eccentricity < smallest_eccentricity) {
            smallest_eccentricity = eccentricity;
            middle_light          = static_cast<u16>(light);
        }
    }
    return middle_light;
}

// Part 1: the ID of the light exactly in the middle of the grid.
constexpr auto part1(std::string_view input) -> Result {
    const auto manual = parse_manual(input);
    const auto graph  = build_grid_graph(manual);
    return find_middle_light(graph);
}

struct Coordinates {
    i32            x;
    i32            y;
    constexpr auto operator<=>(const Coordinates&) const = default;
};

// A symmetry of the square lattice: (x, y) -> (xx*x + xy*y, yx*x + yy*y).
struct Orientation {
    i32 xx;
    i32 xy;
    i32 yx;
    i32 yy;
};

inline constexpr std::array<Orientation, 8> square_orientations = {
    Orientation{.xx = 1,  .xy = 0,  .yx = 0,  .yy = 1 },
    Orientation{.xx = 1,  .xy = 0,  .yx = 0,  .yy = -1},
    Orientation{.xx = -1, .xy = 0,  .yx = 0,  .yy = 1 },
    Orientation{.xx = -1, .xy = 0,  .yx = 0,  .yy = -1},
    Orientation{.xx = 0,  .xy = 1,  .yx = 1,  .yy = 0 },
    Orientation{.xx = 0,  .xy = 1,  .yx = -1, .yy = 0 },
    Orientation{.xx = 0,  .xy = -1, .yx = 1,  .yy = 0 },
    Orientation{.xx = 0,  .xy = -1, .yx = -1, .yy = 0 },
};

constexpr auto apply_orientation(
    const Orientation& orientation,
    Coordinates        point
) -> Coordinates {
    return {
        .x = (orientation.xx * point.x) + (orientation.xy * point.y),
        .y = (orientation.yx * point.x) + (orientation.yy * point.y),
    };
}

struct Placement {
    Orientation orientation;
    Coordinates translation;
};

constexpr auto place(
    Coordinates      point,
    const Placement& placement
) -> Coordinates {
    const auto oriented = apply_orientation(placement.orientation, point);
    return {
        .x = oriented.x + placement.translation.x,
        .y = oriented.y + placement.translation.y,
    };
}

// A light's reconstructed lattice position and its requested position.
using PinnedCoordinates = std::pair<Coordinates, Coordinates>;

// The three pinned lights determine exactly one rotation/reflection and
// translation. Trying all eight symmetries avoids any orientation case analysis.
constexpr auto find_placement(
    const std::array<
        PinnedCoordinates,
        3>& pinned
) -> std::optional<Placement> {
    const auto& [raw_first, target_first]   = pinned.at(0);
    const auto& [raw_second, target_second] = pinned.at(1);
    const auto& [raw_third, target_third]   = pinned.at(2);

    for (const auto& orientation : square_orientations) {
        const auto oriented_first = apply_orientation(orientation, raw_first);
        const auto translation    = Coordinates{
               .x = target_first.x - oriented_first.x,
               .y = target_first.y - oriented_first.y,
        };
        const auto placement = Placement{
            .orientation = orientation,
            .translation = translation,
        };
        if (place(raw_second, placement) == target_second
            and place(raw_third, placement) == target_third) {
            return placement;
        }
    }
    return std::nullopt;
}

constexpr auto find_corners(const GridGraph& graph) -> std::vector<u16> {
    auto corners = std::vector<u16>{};
    for (usize light = 0; light < graph.neighbors_by_light.size(); ++light) {
        if (graph.light_present.at(light) != 0 and graph.neighbors_by_light.at(light).size() == 2) {
            corners.push_back(static_cast<u16>(light));
        }
    }
    return corners;
}

// Assigns lattice coordinates to every light, up to a rotation or reflection.
// Two adjacent corners give the axes: with the origin at (0, 0), a light's
// distances to those corners invert to its (row, column) position.
constexpr auto build_lattice_coordinates(const GridGraph& graph) -> std::vector<Coordinates> {
    const auto light_count           = graph.neighbors_by_light.size();
    auto       distances_from_origin = std::vector<i32>(light_count, -1);
    auto       distances_from_second = std::vector<i32>(light_count, -1);
    auto       queue                 = std::vector<u16>{};

    const auto corners     = find_corners(graph);
    const auto origin      = corners.at(0);
    const auto diameter    = breadth_first_distances(graph, origin, distances_from_origin, queue);
    const auto side_length = (diameter / 2) + 1;

    const auto second_corner_it
        = std::ranges::find_if(corners, [origin, &distances_from_origin, side_length](u16 corner) {
              return corner != origin and distances_from_origin.at(corner) == side_length - 1;
          });
    const auto second_corner = second_corner_it == corners.end() ? u16{0} : *second_corner_it;
    breadth_first_distances(graph, second_corner, distances_from_second, queue);

    auto coordinates = std::vector<Coordinates>(light_count, Coordinates{.x = 0, .y = 0});
    for (usize light = 0; light < light_count; ++light) {
        if (graph.light_present.at(light) == 0) { continue; }

        const auto from_origin = distances_from_origin.at(light);
        const auto from_second = distances_from_second.at(light);
        const auto x           = (from_origin + from_second - (side_length - 1)) / 2;
        const auto y           = (from_origin - from_second + (side_length - 1)) / 2;
        coordinates.at(light)  = Coordinates{.x = x, .y = y};
    }
    return coordinates;
}

struct Anchor {
    u16         light;
    Coordinates target;
};

struct OrientationPins {
    Anchor first;
    Anchor second;
    Anchor third;
};

// Locates `target_light` after rotating/flipping and translating the grid so
// that the three pinned lights land on their requested coordinates.
constexpr auto locate_light(
    std::string_view       input,
    u16                    target_light,
    const OrientationPins& pins
) -> std::optional<Coordinates> {
    const auto manual      = parse_manual(input);
    const auto graph       = build_grid_graph(manual);
    const auto coordinates = build_lattice_coordinates(graph);

    const auto pinned = std::array<PinnedCoordinates, 3>{
        PinnedCoordinates{coordinates.at(pins.first.light),  pins.first.target },
        PinnedCoordinates{coordinates.at(pins.second.light), pins.second.target},
        PinnedCoordinates{coordinates.at(pins.third.light),  pins.third.target },
    };
    const auto placement = find_placement(pinned);
    if (not placement) { return std::nullopt; }
    return place(coordinates.at(target_light), *placement);
}

inline constexpr auto puzzle_orientation_pins = OrientationPins{
    .first  = Anchor{.light = 1, .target = Coordinates{.x = 47, .y = 30}},
    .second = Anchor{.light = 2, .target = Coordinates{.x = 29, .y = 59}},
    .third  = Anchor{.light = 3, .target = Coordinates{.x = 56, .y = 35}},
};

// Part 2: coordinates of light 2026 once the grid is correctly oriented.
constexpr auto part2(std::string_view input) -> Coordinates {
    return locate_light(input, 2026, puzzle_orientation_pins)
        .value_or(Coordinates{.x = -1, .y = -1});
}

namespace tests {
inline constexpr auto input = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3
)";

inline constexpr auto expected_result_p1 = Result{6};

inline constexpr auto example_orientation_pins = OrientationPins{
    .first  = Anchor{.light = 1, .target = Coordinates{.x = 11, .y = 20}},
    .second = Anchor{.light = 2, .target = Coordinates{.x = 10, .y = 22}},
    .third  = Anchor{.light = 3, .target = Coordinates{.x = 12, .y = 20}},
};
inline constexpr auto example_target_light      = u16{7};
inline constexpr auto example_expected_position = Coordinates{.x = 12, .y = 22};

inline constexpr auto puzzle_expected_p1 = Result{1625};
inline constexpr auto puzzle_expected_p2 = Coordinates{.x = 27, .y = 54};
} // namespace tests

} // namespace aoc2026::day06

template <>
struct std::formatter<aoc2026::day06::Coordinates> {
    static constexpr auto parse(std::format_parse_context& context) { return context.begin(); }

    static auto format(
        const aoc2026::day06::Coordinates& coordinates,
        std::format_context&               context
    ) {
        return std::format_to(context.out(), "{},{}", coordinates.x, coordinates.y);
    }
};

// The example manual untangles into this 3x3 grid:
//
//   4--9--2
//   |  |  |
//   1--6--5
//   |  |  |
//   3--8--7
//
// The middle light is 6. It is the only light at distance 2 from all four
// corners, i.e. the light with the smallest eccentricity in the graph.
