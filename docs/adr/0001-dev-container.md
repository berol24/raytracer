# 1. Use a dev container

## Context

The people who will build this ray tracer do not share one laptop or one operating system. A build that depends on whatever compiler happens to be installed locally fails in a different way for each person, and then nobody trusts the tests.

We considered asking every contributor to install a C++20 compiler, CMake and Git on their own machine. That works for one person and drifts as soon as a second machine joins.

## Decision

Development happens in the dev container defined in `.devcontainer/`. The image is `mcr.microsoft.com/devcontainers/cpp:3-debian13`, which already provides g++, CMake and Git. The Dockerfile adds GNU Make and Ninja. Opening the project in VS Code, Cursor or Zed and rebuilding in the container is the supported setup. The container's `postCreateCommand` configures, builds and tests with the `debug` CMake preset.

## Status

Proposed

## Consequences

- Every contributor who uses the container gets the same compiler and the same tools, which is what a partner studio needs before it can change a line.
- Docker is required. Without it, the project can still be built natively (CMake 3.25 and a C++20 compiler), but that is no longer the shared environment.
- The first start builds the image, so it is slow.
- The container is Linux. The Makefile uses Unix commands, and files such as the Makefile must keep Unix line endings.
