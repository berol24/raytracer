#include <catch2/catch_test_macros.hpp>

#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "render/trace.h"

TEST_CASE("trace returns the sphere colour on a hit", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));
    Colour pixel = trace(ray, sphere);

    REQUIRE(pixel.r() == 1);
    REQUIRE(pixel.g() == 0);
    REQUIRE(pixel.b() == 0);
}

TEST_CASE("trace returns black on a miss", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(6, 0, 9), 5, Colour(1, 0, 0));
    Colour pixel = trace(ray, sphere);

    REQUIRE(pixel.r() == 0);
    REQUIRE(pixel.g() == 0);
    REQUIRE(pixel.b() == 0);
}
