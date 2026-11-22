# Agent notes

Build, run, and test from the project root, inside the dev container:

- `make build`
- `make run`
- `make test`
- `make clean`

Architecture decisions are in `docs/adr/`. Read them before changing the build, the tools, or the test setup.

Never go against an accepted ADR. To change a decision, write a new ADR with status Proposed and ask me.

Never set an ADR to Accepted.

Contributor documents are `LICENSE`, `CONTRIBUTING.md` and `CODE_OF_CONDUCT.md`.

New classes go in the folder of their concept, under `src/`, and their tests in the matching folder under `tests/`.

## How we work

- Test-driven development: write a failing test first, then only enough code to make it pass.
- Expected values in tests come from the maths, not from running the code. If a test fails, ask me before changing what it expects.
- One small step at a time. Do only what I ask for, nothing more.
- Keep the C++ simple. No advanced features unless I ask for them.
- Do not build or run anything on the host. The commands above run in the dev container.
