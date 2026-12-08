add_library(day08 INTERFACE)
target_sources(day08 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/day08.hpp)
target_include_directories(day08 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day08
    INTERFACE
        core
        inputs
)
