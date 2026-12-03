include(${PROJECT_SOURCE_DIR}/cmake/input_headers.cmake)

# One input per libs/dayNN directory (new_day.py also edits libs/CMakeLists.txt,
# which re-triggers the configure step and therefore this discovery)
file(
    GLOB day_dirs
    LIST_DIRECTORIES true
    RELATIVE "${PROJECT_SOURCE_DIR}/libs"
    "${PROJECT_SOURCE_DIR}/libs/day[0-9][0-9]"
)
set(days "")
foreach(day_dir IN LISTS day_dirs)
    string(
        REGEX REPLACE "^day0?"
        ""
        day
        "${day_dir}"
    )
    list(APPEND days ${day})
endforeach()

add_library(inputs INTERFACE)
aoc_add_input_headers(inputs 2026 ${days})

# The days static_assert their answers on the full puzzle input, which needs
# more compile-time evaluation than the compilers allow by default
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(inputs INTERFACE /constexpr:steps4294967295)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND MSVC)
    # clang-cl
    target_compile_options(inputs INTERFACE /clang:-fconstexpr-steps=4294967295)
else()
    target_compile_options(
        inputs
        INTERFACE
            $<$<CXX_COMPILER_ID:GNU>:-fconstexpr-ops-limit=4294967296>
            $<$<CXX_COMPILER_ID:Clang,AppleClang>:-fconstexpr-steps=4294967295>
    )
endif()
