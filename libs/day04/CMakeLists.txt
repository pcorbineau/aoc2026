add_library(day04 INTERFACE)
target_sources(day04 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/day04.hpp)
target_include_directories(day04 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day04
    INTERFACE
        core
        inputs
)
