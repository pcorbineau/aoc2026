# AOC2026

My [Advent of Code 2026](https://adventofcode.com/2026) solutions in C++23.

## Build

Requires CMake, Conan 2 and a C++23 compiler.

```sh
conan install . --build=missing
cmake --preset conan-release
cmake --build --preset conan-release
```

Puzzle inputs are downloaded at configure time: copy `.env.example` to `.env` and set your `AOC_SESSION` cookie.

## Run

```sh
./build/Release/app/aoc2026 1               # run day 1
ctest --preset conan-release                # run tests
```

## Adding a new day

All the steps below are automated by a script:

```sh
python3 scripts/new_day.py 2
```

It creates the day from the templates in `scripts/templates/` (`{{name}}` is replaced by e.g. `day02`) and registers it everywhere. It is safe to re-run: existing files and entries are skipped. Then fill in the puzzle example and expected results in the `tests` namespace of the new header, and implement `part1` / `part2`.

### Manual steps

Example for day 2 (replace `02` / `2` with the day you're adding).

1. **Create the library** `libs/day02/`:
   - `libs/day02/CMakeLists.txt` (copy `libs/day01/CMakeLists.txt` and rename `day01` → `day02`).
   - `libs/day02/include/aoc2026/day02.hpp` with a `aoc2026::day02` namespace exposing:

     ```cpp
     constexpr auto part1(std::string_view input) -> Result;
     constexpr auto part2(std::string_view input) -> Result;
     ```

     Put the puzzle's example input and expected answers in a nested `tests` namespace, as in `day01.hpp`.

2. **Register it in `libs/`**:
   - `libs/CMakeLists.txt`: add `add_subdirectory(day02)` and add `day02` to the `days` link list.
   - `libs/include/aoc2026/days.hpp`: add `#include <aoc2026/day02.hpp>`.

3. **Add tests**: create `libs/tests/day02_test.cpp` (based on `day01_test.cpp`), with `static_assert`s on the examples so they're checked at compile time, then in `libs/tests/CMakeLists.txt` add it to the sources of `aoc2026-tests` and link `day02`.

4. **Wire it into the app**:
   - `app/CMakeLists.txt`: add `aoc_download_input(2026 2)` so the input is downloaded.
   - `app/main.cpp`: add `AOC_DAY(2, day02)` next to the existing ones.

5. **Re-configure, build and run**:

   ```sh
   cmake --preset conan-release
   cmake --build --preset conan-release
   ctest --preset conan-release
   ./build/Release/app/aoc2026 2
   ```

Days that aren't registered with `AOC_DAY` print `unimplemented`.
