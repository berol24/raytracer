#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>
#include <optional>

#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "material/material.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("a ray through the triangle hits at t = 1", "[triangle]") {
    Ray ray(Vector(0.5, 0.5, -1), Vector(0, 0, 1));
    Triangle triangle(
        Vector(0, 0, 0), Vector(2, 0, 0), Vector(0, 2, 0), std::make_unique<Material>(Colour(0, 1, 0)));

    std::optional<Hit> hit = triangle.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(1, tolerance));
    requireVectorsEqual(hit->point, Vector(0.5, 0.5, 0));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material->colour(), Colour(0, 1, 0));
}

TEST_CASE("a ray outside the triangle misses", "[triangle]") {
    Ray ray(Vector(1.5, 1.5, -1), Vector(0, 0, 1));
    Triangle triangle(
        Vector(0, 0, 0), Vector(2, 0, 0), Vector(0, 2, 0), std::make_unique<Material>(Colour(0, 1, 0)));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("a triangle behind the ray is missed", "[triangle]") {
    Ray ray(Vector(0.5, 0.5, 1), Vector(0, 0, 1));
    Triangle triangle(
        Vector(0, 0, 0), Vector(2, 0, 0), Vector(0, 2, 0), std::make_unique<Material>(Colour(0, 1, 0)));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("a triangle turns its normal towards the ray", "[triangle]") {
    Ray ray(Vector(0.5, 0.5, -1), Vector(0, 0, 1));
    Triangle triangle(
        Vector(0, 0, 0), Vector(2, 0, 0), Vector(0, 2, 0), std::make_unique<Material>(Colour(0, 1, 0)));

    std::optional<Hit> hit = triangle.hit(ray);
    REQUIRE(hit.has_value());
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
}

TEST_CASE("a ray from the other side hits the triangle", "[triangle]") {
    Ray ray(Vector(0.5, 0.5, 1), Vector(0, 0, -1));
    Triangle triangle(
        Vector(0, 0, 0), Vector(2, 0, 0), Vector(0, 2, 0), std::make_unique<Material>(Colour(0, 1, 0)));

    std::optional<Hit> hit = triangle.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(1, tolerance));
    requireVectorsEqual(hit->point, Vector(0.5, 0.5, 0));
    requireVectorsEqual(hit->normal, Vector(0, 0, 1));
}
