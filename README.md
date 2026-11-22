# raytracer

A maintainable C++ ray tracer for a film studio, built incrementally with TDD.

Licence: [MIT](LICENSE) · [Contributing](CONTRIBUTING.md) · [Code of Conduct](CODE_OF_CONDUCT.md)

For the moment, `make run` writes `image.png`: a shaded red ball on a grey floor, 400 by 300. The floor stops at the horizon, half way up the picture. The classes are in their folders, and each one has tests.

---

## Project structure

```
.
├── .devcontainer/          # Dev container config (VS Code / Cursor / Zed)
├── include/raytracer/      # Leftover greeting header from the bootstrap
├── src/
│   ├── main.cpp            # Writes image.png: a shaded ball on a grey floor
│   ├── image/              # Image: one colour per pixel
│   ├── colour/             # Colour
│   ├── material/           # Material: Lambert's law
│   ├── geometry/           # Ray, Hit, Shape, Sphere, Plane
│   ├── scene/              # Scene: the nearest hit, and the sun
│   ├── render/             # Camera
│   ├── output/             # ImageSaver, PngSaver
│   └── math/               # Vector
├── tests/
│   ├── test_main.cpp       # Catch2 smoke tests
│   ├── test_helpers.h      # Shared vector and colour comparisons
│   ├── math/               # Vector tests
│   ├── image/              # Image tests
│   ├── colour/
│   ├── material/           # Material tests
│   ├── geometry/           # Ray and Sphere tests
│   ├── scene/              # Scene tests
│   ├── render/             # Camera and trace tests
│   └── output/             # PngSaver tests
├── CMakeLists.txt
├── CMakePresets.json
└── Makefile
```

---

## Cross-platform setup

### Option A — Dev container (recommended)

Requires [Docker](https://www.docker.com/) and either:

- **VS Code** or **Cursor** with the [Dev Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers) extension, or
- **Zed** with its built-in dev container support.

1. Open the repository folder in VS Code, Cursor, or Zed.
2. When prompted, click **"Reopen in Container"** (VS Code / Cursor) or **"Use Dev Container"** (Zed).
3. The container image provides GCC, CMake, Git, Ninja and Make. Catch2 3.16.1 is downloaded automatically at the first build.
4. The container configures, builds and runs the tests on creation (`postCreateCommand`).

The first build compiles Catch2, so it takes longer than later builds. It needs a network connection.

### Option B — Native (macOS / Linux / Windows)

Prerequisites:

| Tool | Minimum version |
|------|----------------|
| CMake | 3.25 |
| C++ compiler | GCC 12 / Clang 15 / MSVC 19.34 (C++20) |
| Ninja | any recent |
| GNU Make | any recent |
| Git | any recent |

Then run the commands below from the project root.

---

## Common commands

| Command | What it does |
|---------|-------------|
| `make build` | Configure + compile everything |
| `make run` | Build then launch the program |
| `make test` | Build then run the test suite |
| `make clean` | Delete the `build/` directory |

`run` and `test` both depend on `build`, so they recompile automatically if sources have changed.

---

## Building

```bash
make build
```

<details>
<summary>Raw CMake (if you prefer)</summary>

```bash
# Configure (only needed once, or after changing CMakeLists.txt)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

# Build everything (main binary + test binary)
cmake --build build
```

</details>

The `build/` directory is generated. Do not commit it.

On Windows, outside the container, `make` is not available by default. Use the commands above, then run `build\raytracer.exe`.

---

## Running the program

```bash
make run
```

You should see:

```text
image.png
```

Open that file: a shaded red ball on a grey floor, 400 wide and 300 high. The floor stops at the horizon, half way up. It is an output, so `.gitignore` leaves it out of the repository.

The binary is `./build/raytracer`. On Windows, outside the container, it is `build\raytracer.exe`.

---

## Running the tests

```bash
make test
```

You should see 2 tests pass.

<details>
<summary>More verbose output</summary>

```bash
# Run the test binary directly for Catch2's reporter
./build/raytracer_tests --reporter compact
```

</details>

---

## Test-driven development workflow

Tests live in `tests/`. Add a new `TEST_CASE` before writing the implementation, confirm it fails, then implement until it passes. A new `tests/**/*.cpp` file is picked up on the next build.

Useful Catch2 macros:

| Macro | Purpose |
|-------|---------|
| `REQUIRE(expr)` | Assert; stop test on failure |
| `CHECK(expr)` | Assert; continue on failure |
| `REQUIRE_THROWS(expr)` | Expect an exception |
| `Catch::Approx(x).epsilon(e)` | Floating-point comparison |

Full docs: https://github.com/catchorg/Catch2/blob/devel/docs/tutorial.md

---

## Adding new source files

1. Create the `.cpp` (and its `.h` if needed) under `src/`.
2. Add the `.cpp` to the `raytracer` library in `CMakeLists.txt`.
3. For tests, add a new `.cpp` under `tests/`. The test target already globs `tests/**/*.cpp`.

The code is C++20. The build turns on warnings: `-Wall -Wextra -Wpedantic` for GCC and Clang, and `/W4 /permissive-` for MSVC.
