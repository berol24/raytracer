#include <catch2/catch_test_macros.hpp>

#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "render/trace.h"
#include "test_helpers.h"

TEST_CASE("trace returns the sphere colour on a hit", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0)));

    requireColoursEqual(trace(ray, sphere), Colour(1, 0, 0));
}

TEST_CASE("trace returns black on a miss", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0)));

    requireColoursEqual(trace(ray, sphere), Colour(0, 0, 0));
}
