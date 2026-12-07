#include <catch2/catch_test_macros.hpp>
#include <memory>

#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "render/trace.h"
#include "scene/scene.h"
#include "test_helpers.h"

TEST_CASE("the sun behind the eye lights the centre fully", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(1, 0, 0));
}

TEST_CASE("light from the side shades the centre", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0.6, 0, -0.8));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0.8, 0, 0));
}

TEST_CASE("the off-centre hit is shaded by its normal", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(3, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0.8, 0, 0));
}

TEST_CASE("trace returns black on a miss", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0, 0, 0));
}
