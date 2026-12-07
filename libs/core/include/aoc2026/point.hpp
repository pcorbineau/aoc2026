#pragma once

#include <format>

namespace aoc2026 {

// A 2D point, also used as a displacement between two points.
template <typename T>
struct Point {
    T x;
    T y;

    constexpr auto operator<=>(const Point&) const = default;

    [[nodiscard]] friend constexpr auto operator+(
        const Point& lhs,
        const Point& rhs
    ) noexcept -> Point {
        return {.x = lhs.x + rhs.x, .y = lhs.y + rhs.y};
    }

    [[nodiscard]] friend constexpr auto operator-(
        const Point& lhs,
        const Point& rhs
    ) noexcept -> Point {
        return {.x = lhs.x - rhs.x, .y = lhs.y - rhs.y};
    }
};

// The displacement turned by a quarter turn: (x, y) -> (-y, x).
template <typename T>
[[nodiscard]] constexpr auto quarter_turn(const Point<T>& point) noexcept -> Point<T> {
    return {.x = -point.y, .y = point.x};
}

} // namespace aoc2026

template <typename T>
struct std::formatter<aoc2026::Point<T>> {
    static constexpr auto parse(std::format_parse_context& context) noexcept {
        return context.begin();
    }

    static auto format(
        const aoc2026::Point<T>& point,
        std::format_context&     context
    ) {
        return std::format_to(context.out(), "{},{}", point.x, point.y);
    }
};
