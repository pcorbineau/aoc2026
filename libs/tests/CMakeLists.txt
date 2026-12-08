find_package(Catch2 CONFIG REQUIRED)
include(Catch)

add_executable(aoc2026-tests)
target_sources(
    aoc2026-tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/day01_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/day02_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/day03_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/day04_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/day05_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/day06_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/day07_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/day08_test.cpp
)
target_link_libraries(
    aoc2026-tests
    PRIVATE
        Catch2::Catch2WithMain
        day01
        day02
        day03
        day04
        day05
        day06
        day07
        day08
)

catch_discover_tests(aoc2026-tests)
