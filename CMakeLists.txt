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

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.16.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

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
  src/geometry/ray.cpp
  src/geometry/sphere.cpp
  src/geometry/plane.cpp
  src/geometry/triangle.cpp
  src/scene/scene.cpp
  src/image/image.cpp
  src/render/camera.cpp
  src/render/trace.cpp
  src/output/png_saver.cpp
)
target_include_directories(raytracer PUBLIC include src)
target_link_libraries(raytracer PRIVATE lodepng)
raytracer_warnings(raytracer)

add_executable(raytracer_main src/main.cpp)
set_target_properties(raytracer_main PROPERTIES OUTPUT_NAME raytracer)
target_link_libraries(raytracer_main PRIVATE raytracer)
raytracer_warnings(raytracer_main)

if(BUILD_TESTING)
  # CONFIGURE_DEPENDS picks up a new tests/**/*.cpp on the next build.
  file(GLOB_RECURSE raytracer_test_sources CONFIGURE_DEPENDS tests/*.cpp)
  add_executable(raytracer_tests ${raytracer_test_sources})
  target_link_libraries(raytracer_tests PRIVATE raytracer Catch2::Catch2WithMain lodepng)
  target_include_directories(raytracer_tests PRIVATE tests)
  raytracer_warnings(raytracer_tests)

  list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
  include(Catch)
  catch_discover_tests(raytracer_tests)
endif()
