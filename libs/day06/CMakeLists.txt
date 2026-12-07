add_library(day06 INTERFACE)
target_sources(day06 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/day06.hpp)
target_include_directories(day06 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day06
    INTERFACE
        core
        inputs
)
