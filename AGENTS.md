# Repository Guidelines

c++ classes for managing and generating things needed for an ARPG game.

## Project Structure & Module Organization
- Documentation lives in `doc/`
- Data and data tooling live under `data/test/`.
- Third-party helpers are vendored in `external/`.
- CMake build output is expected in `build/`.

## Coding Style & Naming Conventions
- Language: C++ (up to C++20). Tab indentation for blocks. Otherwise Allman style.
- Naming: lower_snake_case for functions and variables, `ALL_CAPS` for macros/constants, `snake_case` enums.

## Testing Guidelines
- Tests use plain `assert()` in standalone executables.
- Add new tests under `tests/` and include them in `CMakeLists.txt`
- Run `git diff --check` to verify not leaving any trailing spaces.

## General notes
- Any results that are retained or cached or change game state must be deterministic.
- Results that merely displayed to the user do not have to be fully deterministic.
- We do not trust floating point to be deterministic between all platforms.

## Abilities management
- The code is in `argpstats.h` and documentation in `doc/Abilities.md`. Unit tests in `tests/stats_test.cpp`.
- This code is expected to be called very often, so needs to be fast and should cache results as much as possible.

## Modifiers management
- The code is in `mods.cpp`, interface in `mods.h`, and documentation in `doc/Modifiers.md`. Unit tests in `tests/mods_test.cpp`.

## Item generation
- The code is in `item.cpp`, interface in `item.h`, and documentation in `doc/Items.md`. Unit tests in `tests/item_test.cpp`.

## Creature generation
- The code is in `creature.cpp`, interface in `creature.h`, and documentation in `doc/Creatures.md`. Unit tests in `tests/creature_test.cpp`.
- Creatures are also sometimes referred to as 'monsters'. But the correct term is creature.
