#include <catch2/catch_test_macros.hpp>
#include <memory>

#include "geometry/mesh.h"
#include "geometry/plane.h"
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

TEST_CASE("a lit point keeps its colour times ambient plus the cosine", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.setAmbient(0.1);
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    // n·l is 1, so the colour is 1 × (0.1 + 1).
    requireColoursEqual(trace(ray, scene), Colour(1.1, 0, 0));
}

TEST_CASE("a point with a sphere between it and the sun keeps only the ambient colour", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.setAmbient(0.1);
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 0), 1, std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0.1, 0, 0));
}

TEST_CASE("a point facing away from the sun keeps only the ambient colour", "[trace]") {
    Ray ray(Vector(0, 1, -1), Vector(0, -1, 0));
    Scene scene(Vector(0, -1, 0));
    scene.setAmbient(0.1);
    scene.add(std::make_unique<Plane>(Vector(0, 0, 0), Vector(0, 1, 0), std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0.1, 0, 0));
}

TEST_CASE("a blocker between a point and the sun leaves only the ambient colour", "[trace]") {
    Ray ray(Vector(0, 1, 0), Vector(0, -1, 0));
    Scene scene(Vector(0, 1, 1));
    scene.setAmbient(0.1);
    scene.add(std::make_unique<Plane>(
        Vector(0, 0, 0), Vector(0, 1, 0), std::make_unique<Material>(Colour(1, 0, 0))));
    scene.add(std::make_unique<Sphere>(
        Vector(0, 1, 1), 0.3, std::make_unique<Material>(Colour(0, 1, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0.1, 0, 0));
}

TEST_CASE("a mesh triangle between a point and the sun leaves only the ambient colour", "[trace]") {
    Ray ray(Vector(0.2, 0.2, 2), Vector(0, 0, -1));
    Scene scene(Vector(1, 0, 1));
    scene.setAmbient(0.1);
    scene.add(std::make_unique<Mesh>(
        Vector(0, 0, 0),
        std::vector<ObjTriangle>{
            ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0)},
            ObjTriangle{Vector(1.2, -1, -1), Vector(1.2, 2, -1), Vector(1.2, 2, 2)},
            ObjTriangle{Vector(1.2, -1, -1), Vector(1.2, 2, 2), Vector(1.2, -1, 2)}},
        std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0.1, 0, 0));
}

TEST_CASE("trace returns the background on a miss", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.setBackground(Colour(0.45, 0.62, 0.85));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    requireColoursEqual(trace(ray, scene), Colour(0.45, 0.62, 0.85));
}
