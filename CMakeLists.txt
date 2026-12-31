cmake_minimum_required(VERSION 3.25)

project(raytracer
  VERSION 0.1.0
  DESCRIPTION "Student ray tracer"
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
include(FetchContent)

# The dev container image keeps these sources so make build can run offline.
set(raytracer_deps /opt/raytracer-deps)
if(EXISTS "${raytracer_deps}/catch2")
  set(FETCHCONTENT_SOURCE_DIR_CATCH2 "${raytracer_deps}/catch2")
  set(FETCHCONTENT_SOURCE_DIR_NLOHMANN_JSON "${raytracer_deps}/nlohmann_json")
  set(FETCHCONTENT_SOURCE_DIR_LODEPNG "${raytracer_deps}/lodepng")
  set(FETCHCONTENT_SOURCE_DIR_STB "${raytracer_deps}/stb")
endif()

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.16.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

# LodePNG publishes no git tags. This commit is version 20261102.
FetchContent_Declare(
  lodepng
  GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
  GIT_TAG 7b2893e35891c0c85bee5595caafaf3c2044b409
)
FetchContent_MakeAvailable(lodepng)

add_library(lodepng STATIC ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepng PUBLIC ${lodepng_SOURCE_DIR})
if(MSVC)
  target_compile_options(lodepng PRIVATE /w)
else()
  target_compile_options(lodepng PRIVATE -w)
endif()

# stb publishes no releases. This commit is stb_image_write 1.19.
FetchContent_Declare(
  stb
  GIT_REPOSITORY https://github.com/nothings/stb.git
  GIT_TAG 6b5799bae8a1fe3792691ef4b72ae26434c3e799
)
FetchContent_MakeAvailable(stb)

add_library(stb_image_write STATIC src/output/stb_image_write.cpp)
target_include_directories(stb_image_write PUBLIC ${stb_SOURCE_DIR})
if(MSVC)
  target_compile_options(stb_image_write PRIVATE /w)
else()
  target_compile_options(stb_image_write PRIVATE -w)
endif()

add_library(stb_image STATIC src/output/stb_image.cpp)
target_include_directories(stb_image PUBLIC ${stb_SOURCE_DIR})
if(MSVC)
  target_compile_options(stb_image PRIVATE /w)
else()
  target_compile_options(stb_image PRIVATE -w)
endif()

function(raytracer_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()

add_library(raytracer
  src/math/vector.cpp
  src/colour/colour.cpp
  src/material/material.cpp
  src/material/mirror.cpp
  src/geometry/ray.cpp
  src/geometry/sphere.cpp
  src/geometry/plane.cpp
  src/geometry/triangle.cpp
  src/geometry/obj_reader.cpp
  src/geometry/mesh.cpp
  src/scene/scene.cpp
  src/scene/scene_reader.cpp
  src/image/image.cpp
  src/render/camera.cpp
  src/render/trace.cpp
  src/render/tile.cpp
  src/output/png_saver.cpp
  src/output/jpeg_saver.cpp
)
target_include_directories(raytracer PUBLIC include src)
target_link_libraries(raytracer PRIVATE lodepng stb_image_write nlohmann_json::nlohmann_json)
raytracer_warnings(raytracer)

# The farm uses POSIX sockets, like the example. On Windows, use the dev container.
if(NOT WIN32)
  target_sources(raytracer PRIVATE
    src/farm/picture.cpp
    src/farm/tiles.cpp
    src/farm/task_queue.cpp
    src/farm/sha256.cpp
    src/farm/farm_main.cpp
    src/protocol/messages.cpp
    src/net/connection.cpp
    src/console/console.cpp
    src/controller/controller.cpp
    src/worker/worker.cpp
  )
  find_package(Threads REQUIRED)
  target_link_libraries(raytracer PUBLIC Threads::Threads)
endif()

add_executable(raytracer_main src/main.cpp)
set_target_properties(raytracer_main PROPERTIES OUTPUT_NAME raytracer)
target_link_libraries(raytracer_main PRIVATE raytracer)
raytracer_warnings(raytracer_main)

if(BUILD_TESTING)
  # CONFIGURE_DEPENDS picks up a new tests/**/*.cpp on the next build.
  file(GLOB_RECURSE raytracer_test_sources CONFIGURE_DEPENDS tests/*.cpp)
  if(WIN32)
    list(FILTER raytracer_test_sources EXCLUDE REGEX "[/\\\\](farm|protocol)[/\\\\]")
  endif()
  add_executable(raytracer_tests ${raytracer_test_sources})
  target_link_libraries(raytracer_tests PRIVATE raytracer Catch2::Catch2WithMain lodepng stb_image)
  target_include_directories(raytracer_tests PRIVATE tests)
  raytracer_warnings(raytracer_tests)

  list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
  include(Catch)
  catch_discover_tests(raytracer_tests)
endif()
