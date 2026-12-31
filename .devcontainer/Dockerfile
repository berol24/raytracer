FROM mcr.microsoft.com/devcontainers/cpp:3-debian13

# The image already has g++, CMake, and Git. Ninja is the generator the
# CMake presets use, so the build directory looks the same on every host.
# Make is the short command layer over those presets.
RUN apt-get update \
    && export DEBIAN_FRONTEND=noninteractive \
    && apt-get install -y --no-install-recommends make ninja-build \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# The client runs make build as an ordinary user, not root.
USER vscode