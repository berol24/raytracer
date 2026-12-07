# 12. Read JSON scene files with nlohmann/json

## Context

The partner's set is a JSON file. The program reads it instead of building the scene in `main`. JSON is nested, so we use a library rather than write a parser ourselves.

We compared four options:

- **nlohmann/json.** Under the MIT licence, one header (`json.hpp`), a C++ API, and releases we can pin. The group pins tag `v3.11.3`.
- **RapidJSON.** Under the MIT licence and fast, with a C API of allocators and macros.
- **simdjson.** Very fast, with a heavier API, more than a scene reader needs.
- **Writing the parser ourselves.** No dependency, and every nested object and every error is ours.

## Decision

We read JSON scene files with `nlohmann/json`, pinned to tag `v3.11.3`, from https://github.com/nlohmann/json. CMake downloads it with `FetchContent`, like Catch2.

Only the scene reader includes `json.hpp`. The reader builds a `Material` when reflectivity is 0 and a `Mirror` when it is above 0. The shapes still do not name either class.

## Status

Proposed

## Consequences

- The program can read the partner's JSON scene files instead of building the scene in `main`.
- The first configure needs network access to download `nlohmann/json`, as it already does for Catch2.
- Only the scene reader depends on `json.hpp`, so changing the JSON library affects only that reader.
- The scene reader is a new component to build and maintain, and it must know both `Material` and `Mirror` to choose between them from reflectivity, while the shapes still do not name either class.
- Upgrading `nlohmann/json` is a manual change of the pinned tag `v3.11.3`.
