# 5. One folder per concept

## Context

A ray tracer grows many classes: vectors, rays, colours, shapes, materials, cameras, images. One flat `src/` folder makes it hard to tell them apart, and it is not obvious which test belongs to which class.

We want to find a class, and its tests, from its concept. We do this while the project is still small enough to move.

We considered leaving every file in one folder until the list became painful. By then the includes and the CMake lists would all have to change at once.

## Decision

Each concept has its own folder under `src/`, with its header next to its source. For example, `Vector` lives in `src/math/vector.h` and `src/math/vector.cpp`.

Tests mirror that layout under `tests/`. Includes start from `src/`, for example `#include "math/vector.h"`, because `raytracer` exposes `src` as an include directory.

## Status

Proposed

## Consequences

- A class is found from the folder of its concept, and an include shows where a header comes from.
- Moving a file means updating `CMakeLists.txt`, the includes that name it, and the matching test.
- Someone has to decide which concept a class belongs to. A folder with a single file looks like overkill at first.
- Nothing in a folder separates its public headers from its private ones.

## Left out for now

- **Namespaces**, such as `raytracer::Vector`. Worth it when two classes want the same name, or when another studio uses this code inside its own.
- **One library per folder.** Worth it when the build should stop `math/` from depending on `render/`, or when build times grow.
- **A separate `include/` folder** for public headers. Worth it when we ship the ray tracer as a library and must say which headers are public. `include/raytracer/hello.hpp` is a leftover from the bootstrap, not that split.
