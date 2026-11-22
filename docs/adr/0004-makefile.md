# 4. Use a Makefile for day-to-day commands

## Context

Configuring, building and testing through CMake is several long commands. We will type them all day, and a new contributor should not have to remember the preset names to check that the project still works.

The CMake presets in `CMakePresets.json` were the alternative. They already build and test, but `cmake --preset debug`, `cmake --build --preset debug` and `ctest --preset debug` are not short enough to be the commands in the README.

## Decision

A `Makefile` at the repository root is the command layer inside the dev container:

- `make build` configures with `cmake -S . -B build`, then compiles.
- `make run` builds, then launches `./build/raytracer`.
- `make test` builds, then runs CTest from `build/` with output on failure.
- `make clean` deletes the `build/` directory.

`AGENTS.md` and `CONTRIBUTING.md` name these as the commands to use.

## Status

Proposed

## Consequences

- The daily commands are `make build`, `make run`, `make test` and `make clean`.
- GNU Make is not part of a default Windows install. The dev container image installs it. On Windows outside the container, the CMake commands in the README are the fallback.
- The recipes use Unix shell syntax (`rm -rf`, `./build/raytracer`), so the Makefile is the shortcut for the container, Linux and macOS.
- `make clean` removes `build/`, including the Catch2 and LodePNG sources that `FetchContent` placed there. The next build needs network access again.
