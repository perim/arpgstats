ARPG Stats Library
==================

This is a library for doing some of the internal game state calculations for an action
role-playing game (ARPG). It has a number of different interconnected modules.

These are:
* [The character ability management module](doc/Abilities.md)
* [The modifiers management module](doc/Modifiers.md)
* [Item generation module](doc/Items.md)
* [Creature and tribe generation module](doc/Creatures.md)

The library is written to be fast and there are some sacrifices made to ensure that
this is the case. The game is assumed to require fully deterministic operation across
a variety of platforms, and as such avoids the use of floating point operations or any
other platform-dependent sources of non-determinism.

## Building

The library is built with CMake:

    cmake -S . -B build
    make -C build
    ctest --test-dir build   # run the unit tests

To use it from another project, add it as a subdirectory and link the
`arpgstats` target:

    add_subdirectory(external/arpgstats)
    target_link_libraries(yourgame PRIVATE arpgstats)

arpgstats depends on libdicey. By default the vendored copy in `external/libdicey`
is built. If you already have your own copy of libdicey, point `ARPGSTATS_DICEY_PATH`
at the library file to link that instead of building the vendored one:

    cmake -S . -B build -DARPGSTATS_DICEY_PATH=/path/to/libdicey.a

Note that the arpgstats headers include the vendored libdicey headers, so an
external libdicey must be built from an ABI compatible version.

When built as the top level project, `cmake --install` installs the library,
the headers and the data files, so you can also link the installed
`libarpgstats.a` and include `<arpgstats/creature.h>` etc.
