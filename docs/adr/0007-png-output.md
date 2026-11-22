# 7. Save images as PNG with LodePNG

## Context

The client opens our images in ordinary viewers, so we save them as PNG. PNG is compressed and has checksums, so we use a library rather than write the format ourselves.

We compared four options:

- **libpng.** The reference library. Its API is in C and takes many calls to save one image, and it is not in our dev container.
- **stb_image_write.** A single header, in the public domain. Its API is in C with raw pointers, and its PNG files are larger.
- **LodePNG.** One `.cpp` and one `.h`, under the zlib licence, with no dependencies. Its API is in C++ and uses `std::vector`. It is slower than the others at saving.
- **Writing PPM ourselves.** No library is needed, but most viewers cannot open PPM, and the files are far bigger.

## Decision

We save images with LodePNG, from https://github.com/lvandeve/lodepng. CMake downloads it with `FetchContent`, like Catch2, pinned to commit `7b2893e35891c0c85bee5595caafaf3c2044b409`, because LodePNG publishes no releases.

Only `src/output/png_saver.cpp` includes `lodepng.h` in the program. It sits behind our interface `ImageSaver`. The PNG test includes the header too, so it can read the file back. Changing library or format means writing one new class.

## Status

Proposed

## Consequences

- The client can open the image in an ordinary viewer.
- LodePNG is not installed in the dev container. The first configure needs network access to download it, as it already does for Catch2.
- There are no releases to follow. Upgrading is a manual change of the pinned commit.
- LodePNG is slower than the other libraries at saving. We accept that for a C++ API and two files with no dependencies.
- `ImageSaver` is one more layer, and `PngSaver` is its only implementation for now.
