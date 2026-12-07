#pragma once

#include <aoc2026/types.hpp>

#include <optional>
#include <vector>

namespace aoc2026 {

inline constexpr auto unreached = i32{-1};

// Breadth-first search over nodes numbered 0..node_count-1.
// `neighbors(node)` returns a range of the nodes reachable in one step.
// Returns the number of steps from `source` to every node (`unreached` when the
// node cannot be reached, or only beyond `max_depth` steps).
template <typename NeighborsFn>
[[nodiscard]] constexpr auto bfs_distances(
    const usize              node_count,
    const NeighborsFn&       neighbors,
    const usize              source,
    const std::optional<i32> max_depth = std::nullopt
) -> std::vector<i32> {
    auto distances = std::vector<i32>(node_count, unreached);
    auto queue     = std::vector<usize>{};
    queue.reserve(node_count);

    distances.at(source) = 0;
    queue.push_back(source);

    // The queue grows while it is being read, so an index loop is the
    // simplest way to walk it without a separate std::queue allocation.
    for (usize head = 0; head < queue.size(); ++head) {
        const auto node  = queue.at(head);
        const auto depth = distances.at(node);
        if (max_depth.has_value() and depth >= *max_depth) { continue; }

        for (const auto next : neighbors(node)) {
            const auto index = static_cast<usize>(next);
            if (distances.at(index) == unreached) {
                distances.at(index) = depth + 1;
                queue.push_back(index);
            }
        }
    }
    return distances;
}

} // namespace aoc2026
