# 2. Use CMake and CTest

## Context

The project has to compile on the Linux dev container and, when someone works outside it, on macOS and Windows. A hand-written Makefile or a Visual Studio project would describe the build for one platform only.

We need one description of the targets, the C++ standard and the tests, and a way to run those tests and report pass or fail.

## Decision

`CMakeLists.txt` is the build description. The project is C++20, the ray tracer code lives in the `raytracer` library, and `raytracer_main` is the program. `include(CTest)` turns testing on. `CMakePresets.json` defines `debug` and `release` presets that generate Ninja build files. The minimum CMake version is 3.25.

CTest runs the test executable. Catch2 registers each `TEST_CASE` with CTest, so a failure names the case.

## Status

Proposed

## Consequences

- One `CMakeLists.txt` is the build for every platform. CMake generates the native build files.
- CMake is another language to learn on top of C++.
- The presets and the Makefile both drive CMake. They must be kept in agreement when the build layout changes. Today the presets write to `build/debug`, while `make build` writes to `build/`.
