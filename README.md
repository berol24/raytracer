# raytracer

A maintainable C++ ray tracer for a film studio, built incrementally with TDD.

This commit only bootstraps the C++ project. It compiles, runs and tests. The ray tracer itself is not here yet.

---

## Project structure

```
.
├── .devcontainer/          # Dev container config (VS Code / Cursor / Zed)
├── include/raytracer/      # Public greeting header
├── src/
│   ├── hello.cpp           # Greeting used to prove the build
│   └── main.cpp            # Program entry point
├── tests/
│   └── test_main.cpp       # Catch2 smoke tests
├── CMakeLists.txt
└── CMakePresets.json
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
| Git | any recent |

Then run the commands below from the project root.

---

## Common commands

Run these from the repository root. The `debug` preset is the one to use day to day.

| Command | What it does |
|---------|-------------|
| `cmake --preset debug` | Configure (first time, and after `CMakeLists.txt` changes) |
| `cmake --build --preset debug` | Compile |
| `ctest --preset debug` | Run the tests |

```bash
cmake --preset debug
cmake --build --preset debug
./build/debug/raytracer
ctest --preset debug
```

On Windows, outside the container, the program is `build\debug\raytracer.exe`.

The `build/` directory is generated. Do not commit it.

---

## Running the Hello World demo

```bash
./build/debug/raytracer
```

You should see:

```text
Hello, Raytracer!
```

---

## Running the tests

```bash
ctest --preset debug
```

You should see 2 tests pass. For Catch2's own reporter:

```bash
./build/debug/raytracer_tests --reporter compact
```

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
