# 10. Save JPEG files with stb_image_write

## Context

The screening room's preview tool only opens JPEG files. PNG is not enough for that tool, so `make run` must write a JPEG.

JPEG is a compressed format, and a lossy one. We use a library rather than write the format ourselves.

We compared four options:

- **libjpeg-turbo.** The library most programs use for JPEG. Its API is in C and takes many calls to save one image, and it is not in our dev container.
- **stb_image_write.** The single header we already compared for PNG. It is public domain, and also offered under the MIT licence. It writes a baseline JPEG through one C function, with raw pointers. The quality is a number from 1 to 100. The files are not the smallest.
- **LodePNG.** We already use it for PNG. It does not write JPEG.
- **Writing JPEG ourselves.** No library is needed, but a JPEG file is a DCT, a quantisation and a Huffman coding. That is a large amount of code for a format a library already writes.

## Decision

We save JPEG files with `stb_image_write` version 1.19, from https://github.com/nothings/stb, pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799`, because stb publishes no releases. CMake downloads it with `FetchContent`, like Catch2 and LodePNG.

`src/output/stb_image_write.cpp` compiles the library. Only `src/output/jpeg_saver.cpp` includes `stb_image_write.h` in the rest of the program. It sits behind `ImageSaver`, next to `PngSaver`. `src/output/stb_image.cpp` compiles the reader. The JPEG test includes `stb_image.h` from the same repository, so it can read the file back. The file we write is `image.jpeg`. The library's function is named `jpg`. Both names are the same format.

## Status

Proposed

## Consequences

- The screening room can open the image.
- JPEG throws detail away. A test cannot demand the exact bytes, as the PNG test does. It checks that the file decodes, that the width and height match, and that the colours are close.
- stb is not installed in the dev container. The first configure needs network access to download it.
- There are no releases to follow. Upgrading is a manual change of the pinned commit.
- `PngSaver` stays. `JpegSaver` is the second saver the PNG decision left room for.
