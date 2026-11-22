# Agent notes

Build, run, and test from the project root, inside the dev container:

- `cmake --preset debug` configures the project
- `cmake --build --preset debug` compiles it
- `./build/debug/raytracer` runs it
- `ctest --preset debug` runs the tests

Architecture decisions are in `docs/adr/`. Read them before changing the build, the tools, or the test setup.

Never go against an accepted ADR. To change a decision, write a new ADR with status Proposed and ask me.

Never set an ADR to Accepted.
