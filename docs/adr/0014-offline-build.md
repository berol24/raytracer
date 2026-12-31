# 14. Keep the FetchContent sources in the dev container image

## Context

The client builds the image from `.devcontainer/`, then runs `make build`. `postCreateCommand` is not run. Once the project is built, `make controller` and `make worker` must not download anything: the room may have no internet.

ADR 3, ADR 7, ADR 10 and ADR 12 download Catch2, LodePNG, stb and nlohmann/json with `FetchContent` on the first configure. A fresh clone with no `build/` directory then needs GitHub. We measured that: `make build` with `--network none` fails while cloning Catch2.

A second `make build` in a tree that already has `build/_deps` succeeds offline. The client’s first `make build` is a fresh clone.

## Decision

The Dockerfile clones the same pinned sources into `/opt/raytracer-deps` while the image is built.

`CMakeLists.txt` sets `FETCHCONTENT_SOURCE_DIR_*` to those directories when they exist. `FetchContent` then uses them and does not clone.

The pins stay the ones already chosen: Catch2 `v3.16.1`, nlohmann/json `v3.11.3`, LodePNG `7b2893e35891c0c85bee5595caafaf3c2044b409`, stb `6b5799bae8a1fe3792691ef4b72ae26434c3e799`.

If the directories are absent, CMake still downloads with `FetchContent`, as before.

## Status

Proposed

## Consequences

- The client’s `make build` can run with no internet, from a fresh clone, in the image built from the Dockerfile.
- Building the image still needs network, as it already does to pull the base image and install Make and Ninja.
- Changing a pin means changing both `CMakeLists.txt` and the Dockerfile.
- Outside that image, the first configure still downloads, unless the same directories are present.
