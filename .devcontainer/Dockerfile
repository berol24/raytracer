FROM mcr.microsoft.com/devcontainers/cpp:3-debian13

# The image already has g++, CMake, and Git. Ninja is the generator the
# CMake presets use, so the build directory looks the same on every host.
# Make is the short command layer over those presets.
RUN apt-get update \
    && export DEBIAN_FRONTEND=noninteractive \
    && apt-get install -y --no-install-recommends make ninja-build \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# Same pins as CMakeLists.txt. make build can then run with no internet.
RUN mkdir -p /opt/raytracer-deps \
    && git clone --depth 1 --branch v3.16.1 https://github.com/catchorg/Catch2.git /opt/raytracer-deps/catch2 \
    && git clone --depth 1 --branch v3.11.3 https://github.com/nlohmann/json.git /opt/raytracer-deps/nlohmann_json \
    && git clone https://github.com/lvandeve/lodepng.git /opt/raytracer-deps/lodepng \
    && git -C /opt/raytracer-deps/lodepng checkout 7b2893e35891c0c85bee5595caafaf3c2044b409 \
    && git clone https://github.com/nothings/stb.git /opt/raytracer-deps/stb \
    && git -C /opt/raytracer-deps/stb checkout 6b5799bae8a1fe3792691ef4b72ae26434c3e799 \
    && chmod -R a+rX /opt/raytracer-deps

# The client runs make build as an ordinary user, not root.
USER vscode