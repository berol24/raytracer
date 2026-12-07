#include <catch2/catch_test_macros.hpp>
#include <memory>

#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "material/mirror.h"
#include "render/trace.h"
#include "scene/scene.h"
#include "test_helpers.h"

TEST_CASE("a mirror mixes its local colour with the reflected colour", "[mirror]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.setAmbient(0);
    scene.setBackground(Colour(0, 0, 1));
    scene.setReflectionLimit(4);
    scene.add(std::make_unique<Sphere>(
        Vector(0, 0, 9), 5, std::make_unique<Mirror>(Colour(1, 0, 0), 0.5)));

    requireColoursEqual(trace(ray, scene), Colour(0.5, 0, 0.5));
}

TEST_CASE("a mirror with 0 reflections left returns only its local colour", "[mirror]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.setAmbient(0);
    scene.setBackground(Colour(0, 0, 1));
    scene.setReflectionLimit(0);
    scene.add(std::make_unique<Sphere>(
        Vector(0, 0, 9), 5, std::make_unique<Mirror>(Colour(1, 0, 0), 0.5)));

    requireColoursEqual(trace(ray, scene), Colour(1, 0, 0));
}

TEST_CASE("a plain material ignores the reflection limit and does not bounce", "[mirror]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.setAmbient(0);
    scene.setBackground(Colour(0, 0, 1));
    scene.setReflectionLimit(4);
    scene.add(std::make_unique<Sphere>(
        Vector(0, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(1, 0, 0));
}
