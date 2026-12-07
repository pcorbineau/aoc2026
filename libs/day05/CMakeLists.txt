add_library(day05 INTERFACE)
target_sources(day05 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/day05.hpp)
target_include_directories(day05 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day05
    INTERFACE
        core
        inputs
)
