#include <catch2/catch_test_macros.hpp>
#include <algorithm>
#include <cmath>
#include <memory>

#include "geometry/plane.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "material/mirror.h"
#include "render/camera.h"
#include "render/trace.h"
#include "scene/scene.h"
#include "test_helpers.h"

namespace {

unsigned char toByte(double value) {
    double clamped = std::min(std::max(value, 0.0), 1.0);
    return static_cast<unsigned char>(std::floor(clamped * 255.0));
}

}

TEST_CASE("a mirror mixes its local colour with the reflected colour", "[mirror]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.setAmbient(0);
    scene.setBackground(Colour(0, 0, 1));
    scene.setReflectionLimit(4);
    scene.add(std::make_unique<Sphere>(
        Vector(0, 0, 9), 5, std::make_unique<Mirror>(Colour(1, 0, 0), 0.5)));

    // Local (1, 0, 0) plus half the sky (0, 0, 1). The surface colour is not scaled down.
    requireColoursEqual(trace(ray, scene), Colour(1, 0, 0.5));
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

TEST_CASE("a polished floor adds its shaded colour to the reflected sky", "[mirror]") {
    Ray ray(Vector(0, 1, 0), Vector(0, -1, 0));
    Vector sunTravel(1, -1.5, 0.8);
    Scene scene(-1.0 * sunTravel);
    scene.setAmbient(0.1);
    scene.setBackground(Colour(0.45, 0.62, 0.85));
    scene.setReflectionLimit(1);
    scene.add(std::make_unique<Plane>(
        Vector(0, -1, 0),
        Vector(0, 1, 0),
        std::make_unique<Mirror>(Colour(0.5, 0.5, 0.5), 0.3)));

    Vector toLight = (-1.0 * sunTravel).normalised();
    double lit = Vector(0, 1, 0).dot(toLight);
    Colour surface(0.5, 0.5, 0.5);
    Colour sky(0.45, 0.62, 0.85);
    Colour expected = (0.1 + lit) * surface + 0.3 * sky;

    requireColoursEqual(trace(ray, scene), expected);
}

TEST_CASE("a floor pixel beside the ball's reflection stays the lit floor reflecting the sky", "[mirror]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 1);
    Vector sunTravel(1, -1.5, 0.8);
    Scene scene(-1.0 * sunTravel);
    scene.setAmbient(0.1);
    scene.setBackground(Colour(0.45, 0.62, 0.85));
    scene.setReflectionLimit(1);
    scene.add(std::make_unique<Sphere>(
        Vector(0, 0, 6), 1, std::make_unique<Mirror>(Colour(0.2, 0.6, 0.3), 0.5)));
    scene.add(std::make_unique<Plane>(
        Vector(0, -1, 0), Vector(0, 1, 0), std::make_unique<Mirror>(Colour(0.5, 0.5, 0.5), 0.5)));

    // Lit floor reflecting the sky: 0.4303 + 0.5 × (0.45, 0.62, 0.85) = (0.6553, 0.7403, 0.8553).
    Ray left = camera.rayThroughPixel(131, 145, 320, 180);
    Colour leftColour = trace(left, scene);
    REQUIRE(toByte(leftColour.r()) == 167);
    REQUIRE(toByte(leftColour.g()) == 188);
    REQUIRE(toByte(leftColour.b()) == 218);

    Ray right = camera.rayThroughPixel(188, 145, 320, 180);
    Colour rightColour = trace(right, scene);
    REQUIRE(toByte(rightColour.r()) == 167);
    REQUIRE(toByte(rightColour.g()) == 188);
    REQUIRE(toByte(rightColour.b()) == 218);
}
