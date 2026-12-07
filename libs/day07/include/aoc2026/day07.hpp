#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day07.hpp>
#include <aoc2026/point.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace aoc2026::day07 {

inline constexpr auto puzzle_p1_id_target = "SHOVEL";
inline constexpr auto puzzle_p2_id_target = "X";

struct ExactLocation {
    Point<i32> location;

    constexpr auto operator==(const ExactLocation&) const -> bool = default;
};
struct OffsetLocation {
    std::string reference_id;
    Point<i32>  offset;

    constexpr auto operator==(const OffsetLocation&) const -> bool = default;
};
struct BetweenLocation {
    std::string id1;
    std::string id2;

    constexpr auto operator==(const BetweenLocation&) const -> bool = default;
};
struct Instruction {
    std::string                                                  id;
    std::variant<ExactLocation, OffsetLocation, BetweenLocation> location;

    constexpr auto operator==(const Instruction&) const -> bool = default;
};
using InstructionList = std::vector<Instruction>;

[[nodiscard]] constexpr auto parse_signed(std::string_view str) -> i32 {
    if (str.starts_with('+')) { str.remove_prefix(1); }
    return parse_integer<i32>(str);
}

// Parses "X,Y" coordinates, accepting an explicit '+' sign.
[[nodiscard]] constexpr auto parse_point(const std::string_view coords) -> Point<i32> {
    const auto comma = coords.find(',');
    if (comma == std::string_view::npos) { return {}; }
    return {
        .x = parse_signed(coords.substr(0, comma)),
        .y = parse_signed(coords.substr(comma + 1)),
    };
}

// Lines that match none of the known forms parse to an empty Instruction, which is ignored.
[[nodiscard]] constexpr auto parse_line(std::string_view line) -> Instruction {
    line              = strip(line);
    const auto id_end = line.find(" is ");
    if (id_end == std::string_view::npos) { return {}; }
    auto id   = std::string(line.substr(0, id_end));
    auto rest = line.substr(id_end + 4);

    if (rest.starts_with("at ")) {
        const auto location = parse_point(rest.substr(3));
        return {.id = std::move(id), .location = ExactLocation{.location = location}};
    }
    if (rest.starts_with('+') or rest.starts_with('-')) {
        const auto from = rest.find(" from ");
        if (from == std::string_view::npos) { return {}; }
        const auto offset = parse_point(rest.substr(0, from));
        return {
            .id       = std::move(id),
            .location = OffsetLocation{
                                       .reference_id = std::string(rest.substr(from + 6)),
                                       .offset       = offset,
                                       },
        };
    }
    if (rest.starts_with("between ")) {
        rest.remove_prefix(8);
        const auto and_pos = rest.find(" and ");
        if (and_pos == std::string_view::npos) { return {}; }
        return {
            .id       = std::move(id),
            .location = BetweenLocation{
                                        .id1 = std::string(rest.substr(0, and_pos)),
                                        .id2 = std::string(rest.substr(and_pos + 5)),
                                        },
        };
    }
    return {};
}

// Values below this are treated as zero, to absorb floating point rounding errors. An absolute
// threshold is fine here: coefficients are small fractions and coordinates are around 1e4.
inline constexpr auto zero_epsilon = 1e-9;

[[nodiscard]] constexpr auto is_zero(const f64 value) noexcept -> bool {
    return -zero_epsilon < value and value < zero_epsilon;
}

// std::lround is not usable in constant expressions with every compiler.
[[nodiscard]] constexpr auto round_to_i32(const f64 value) noexcept -> i32 {
    return static_cast<i32>(value < 0.0 ? value - 0.5 : value + 0.5);
}

// A linear equation: sum(coefficient * location) == constant, solved for x and y at once
// since every instruction uses the same coefficients on both axes.
struct Equation {
    std::vector<std::pair<usize, f64>> terms;
    Point<f64>                         constant{};

    [[nodiscard]] constexpr auto coefficient(const usize var) const -> f64 {
        const auto it = std::ranges::find(terms, var, &std::pair<usize, f64>::first);
        return it == terms.end() ? 0.0 : it->second;
    }

    // this -= factor * other
    constexpr void subtract(
        const f64       factor,
        const Equation& other
    ) {
        for (const auto& [var, coef] : other.terms) {
            const auto it = std::ranges::find(terms, var, &std::pair<usize, f64>::first);
            if (it == terms.end()) {
                terms.emplace_back(var, -(factor * coef));
            } else {
                it->second -= factor * coef;
            }
        }
        std::erase_if(terms, [](const auto& term) { return is_zero(term.second); });
        constant = {
            .x = constant.x - (factor * other.constant.x),
            .y = constant.y - (factor * other.constant.y),
        };
    }

    constexpr void divide(const f64 divisor) noexcept {
        for (auto& term : terms) { term.second /= divisor; }
        constant = {.x = constant.x / divisor, .y = constant.y / divisor};
    }
};

// An equation fully reduced against every other pivot, where var has coefficient 1.
struct Pivot {
    usize    var;
    Equation equation;
};

struct EquationSystem {
    std::vector<std::string> names;
    std::vector<Equation>    equations;

    [[nodiscard]] constexpr auto index_of(const std::string_view name) -> usize {
        const auto it = std::ranges::find(names, name);
        if (it != names.end()) { return static_cast<usize>(it - names.begin()); }
        names.emplace_back(name);
        return names.size() - 1;
    }

    constexpr void add(const Instruction& instruction) {
        if (instruction.id.empty()) { return; }
        const auto self = index_of(instruction.id);
        if (const auto* exact = std::get_if<ExactLocation>(&instruction.location)) {
            // self = location
            equations.push_back({
                .terms    = {{self, 1.0}                             },
                .constant = {
                             .x = static_cast<f64>(exact->location.x),
                             .y = static_cast<f64>(exact->location.y),
                             },
            });
        } else if (const auto* offset = std::get_if<OffsetLocation>(&instruction.location)) {
            // self - reference = offset
            equations.push_back({
                .terms    = {{self, 1.0}, {index_of(offset->reference_id), -1.0}},
                .constant = {
                             .x = static_cast<f64>(offset->offset.x),
                             .y = static_cast<f64>(offset->offset.y),
                             },
            });
        } else if (const auto* between = std::get_if<BetweenLocation>(&instruction.location)) {
            // 2 * self - id1 - id2 = 0, built with subtract so repeated names are merged
            Equation equation{.terms = {{self, 2.0}}, .constant = {}};
            equation.subtract(1.0, {.terms = {{index_of(between->id1), 1.0}}, .constant = {}});
            equation.subtract(1.0, {.terms = {{index_of(between->id2), 1.0}}, .constant = {}});
            equations.push_back(std::move(equation));
        }
    }
};

// Gauss-Jordan elimination, keeping every pivot equation fully reduced.
[[nodiscard]] constexpr auto eliminate(std::vector<Equation> equations) -> std::vector<Pivot> {
    std::vector<Pivot> pivots;
    for (auto& equation : equations) {
        for (const auto& pivot : pivots) {
            const auto factor = equation.coefficient(pivot.var);
            if (!is_zero(factor)) { equation.subtract(factor, pivot.equation); }
        }
        // Nothing left: a duplicate definition that adds no information. The input is assumed
        // consistent, so a contradicting one (0 = non-zero constant) is ignored too.
        if (equation.terms.empty()) { continue; }

        // Partial pivoting on the largest coefficient keeps rounding errors small.
        const auto [var, coef]
            = *std::ranges::max_element(equation.terms, {}, [](const auto& term) {
                  return term.second < 0.0 ? -term.second : term.second;
              });
        equation.divide(coef);
        for (auto& pivot : pivots) {
            const auto factor = pivot.equation.coefficient(var);
            if (!is_zero(factor)) { pivot.equation.subtract(factor, equation); }
        }
        pivots.push_back({.var = var, .equation = std::move(equation)});
    }
    return pivots;
}

// Some locations (like X) are never defined directly and only appear on the right-hand side,
// and some are defined several times, so following instructions forward is not enough. Treat
// every instruction as a linear equation and solve the whole system instead.
[[nodiscard]] constexpr auto solve(
    const std::string_view id,
    const InstructionList& instructions
) -> Point<i32> {
    EquationSystem system;
    for (const auto& instruction : instructions) { system.add(instruction); }

    const auto it = std::ranges::find(system.names, id);
    if (it == system.names.end()) { return {}; }
    const auto var = static_cast<usize>(it - system.names.begin());

    const auto pivots = eliminate(std::move(system.equations));
    const auto pivot  = std::ranges::find(pivots, var, &Pivot::var);
    if (pivot == pivots.end() or pivot->equation.terms.size() != 1) { return {}; }
    return {
        .x = round_to_i32(pivot->equation.constant.x),
        .y = round_to_i32(pivot->equation.constant.y),
    };
}

[[nodiscard]] constexpr auto parse_instructions(const std::string_view input) -> InstructionList {
    return lines(input) | std::views::transform(parse_line) | std::ranges::to<InstructionList>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Point<i32> {
    return solve(puzzle_p1_id_target, parse_instructions(input));
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Point<i32> {
    return solve(puzzle_p2_id_target, parse_instructions(input));
}

namespace tests {

inline constexpr auto input = R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
)";

inline constexpr auto line_1 = "A is at 10606,13707";
inline constexpr auto line_2 = "B is +17,-161 from A";
inline constexpr auto line_6 = "SHOVEL is between F and C";
inline constexpr auto line_8 = "D is between E and B";

inline constexpr auto expected_result_p1 = Point<i32>{.x = 10185, .y = 13797};

// X is only ever referenced, never defined: X = 2 * M - A
inline constexpr auto input_p2 = R"(A is at 10,20
M is between X and A
M is at 14,22
)";

inline constexpr auto expected_result_p2 = Point<i32>{.x = 18, .y = 24};

inline constexpr auto puzzle_expected_p1 = Point<i32>{.x = 13254, .y = 10308};
inline constexpr auto puzzle_expected_p2 = Point<i32>{.x = 16192, .y = 19655};
} // namespace tests

} // namespace aoc2026::day07
