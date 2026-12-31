#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>
#include <optional>

#include "geometry/mesh.h"
#include "geometry/plane.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "scene/scene.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("the nearer plane wins when it is added second", "[scene]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 2), Vector(0, 0, -1), std::make_unique<Material>(Colour(0, 0, 1))));

    std::optional<Hit> hit = scene.nearestHit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(3, tolerance));
    requireColoursEqual(hit->material->colour(), Colour(0, 0, 1));
}

TEST_CASE("the nearer sphere wins when it is added first", "[scene]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 20), Vector(0, 0, -1), std::make_unique<Material>(Colour(0, 0, 1))));

    std::optional<Hit> hit = scene.nearestHit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
    requireColoursEqual(hit->material->colour(), Colour(1, 0, 0));
}

TEST_CASE("a scene with only a missed sphere hits nothing", "[scene]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, std::make_unique<Material>(Colour(1, 0, 0))));

    REQUIRE_FALSE(scene.nearestHit(ray).has_value());
}

TEST_CASE("a scene normalises toLight", "[scene]") {
    Scene scene(Vector(0, 3, -4));

    requireVectorsEqual(scene.toLight(), Vector(0, 0.6, -0.8));
}

TEST_CASE("a ray from a triangle still hits the next triangle past 1e-4", "[scene]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Mesh>(
        Vector(0, 0, 0),
        std::vector<ObjTriangle>{
            ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0)},
            ObjTriangle{Vector(0, 0, 1), Vector(1, 0, 1), Vector(0, 1, 1)}},
        std::make_unique<Material>(Colour(0, 1, 0))));
    // 5e-5 in front of the first triangle: that hit is below 1e-4, the next one is not.
    Ray ray(Vector(0.2, 0.2, -5e-5), Vector(0, 0, 1));

    std::optional<Hit> hit = scene.nearestHit(ray, 1e-4);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(1.00005, tolerance));
    requireVectorsEqual(hit->point, Vector(0.2, 0.2, 1));
}

TEST_CASE("a ray from a sphere still hits the far side past 1e-4", "[scene]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(
        Vector(0, 0, 0), 1, std::make_unique<Material>(Colour(1, 0, 0))));
    // 5e-5 in front of the near side: that hit is below 1e-4, the far side is not.
    Ray ray(Vector(0, 0, -1.00005), Vector(0, 0, 1));

    std::optional<Hit> hit = scene.nearestHit(ray, 1e-4);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2.00005, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 1));
}
