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
)

# Day 5's part-2 static_assert explores its whole reachable state space, which
# needs more constant evaluation than the compilers allow by default.
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(aoc2026-tests PRIVATE /constexpr:steps4294967295)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND MSVC)
    # clang-cl
    target_compile_options(aoc2026-tests PRIVATE /clang:-fconstexpr-steps=4294967295)
else()
    target_compile_options(
        aoc2026-tests
        PRIVATE
            $<$<CXX_COMPILER_ID:GNU>:-fconstexpr-ops-limit=4294967296>
            $<$<CXX_COMPILER_ID:Clang,AppleClang>:-fconstexpr-steps=4294967295>
    )
endif()

catch_discover_tests(aoc2026-tests)
