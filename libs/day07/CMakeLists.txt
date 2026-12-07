add_library(day07 INTERFACE)
target_sources(day07 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/day07.hpp)
target_include_directories(day07 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day07
    INTERFACE
        core
        inputs
)
