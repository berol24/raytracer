# 13. Build in Release with make build

## Context

The client builds every controller with `make build`, then starts it with `make controller`. Evaluation day compares how fast each group finishes its render.

ADR 4 configures with `cmake -S . -B build` and does not set `CMAKE_BUILD_TYPE`. That build is unoptimized. On set 1, with a bounding box around each mesh, it takes about 55 seconds. The same scene in Release takes about 17 seconds.

A Release build and the current build do not give the same bytes on every pixel: six floor pixels on a shadow edge differ on set 1. RFC 7 already allows a channel to differ by 1, and a few pixels along edges. Speed is marked on the day. The six pixels are not a reason to keep the unoptimized build.

## Decision

`make build` configures with `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`, then compiles.

`make run`, `make test`, `make controller`, `make worker` and `make farm` keep depending on `make build`, so they use that Release build.

The `debug` preset stays available for a Debug build. The commands in ADR 4 stay the daily commands.

## Status

Proposed

## Consequences

- The client’s `make build` produces an optimized binary.
- `make test` runs the tests on that same Release build.
- A Debug build is still possible with the `debug` preset.
- Changing this line changes ADR 4. This ADR records that change. ADR 4 stays Proposed, as every ADR does until the author accepts it.
