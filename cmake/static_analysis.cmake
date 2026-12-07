find_program(CLANG_TIDY_EXE NAMES clang-tidy)
find_program(RUN_CLANG_TIDY_EXE NAMES run-clang-tidy)
find_program(CPPCHECK_EXE NAMES cppcheck)

set(STATIC_ANALYSIS_COMMANDS)

if(CLANG_TIDY_EXE AND RUN_CLANG_TIDY_EXE)
    # Only project sources; headers are selected by HeaderFilterRegex in .clang-tidy
    list(
        APPEND STATIC_ANALYSIS_COMMANDS
        COMMAND
        ${RUN_CLANG_TIDY_EXE}
        -clang-tidy-binary=${CLANG_TIDY_EXE}
        -p=${PROJECT_BINARY_DIR}
        -quiet
        "${PROJECT_SOURCE_DIR}/(app|libs)/"
    )
else()
    message(STATUS "clang-tidy/run-clang-tidy not found: clang-tidy analysis disabled")
endif()

if(CPPCHECK_EXE)
    list(
        APPEND STATIC_ANALYSIS_COMMANDS
        COMMAND
        ${CMAKE_COMMAND}
        -E
        make_directory
        ${PROJECT_BINARY_DIR}/cppcheck
        COMMAND
        ${CPPCHECK_EXE}
        --project=${PROJECT_BINARY_DIR}/compile_commands.json
        --cppcheck-build-dir=${PROJECT_BINARY_DIR}/cppcheck
        --std=c++23
        --enable=warning,style,performance,portability
        --inline-suppr
        --error-exitcode=1
        --quiet
        --suppressions-list=${PROJECT_SOURCE_DIR}/.cppcheck-suppressions
    )
else()
    message(STATUS "cppcheck not found: cppcheck analysis disabled")
endif()

if(STATIC_ANALYSIS_COMMANDS)
    add_custom_target(
        static-analysis
        ${STATIC_ANALYSIS_COMMANDS}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Running static analysis"
        VERBATIM
    )
endif()
