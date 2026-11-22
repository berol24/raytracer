#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "vector.h"

TEST_CASE("Vector add", "[vector]") {
    Vector sum = Vector(3, 4, 0) + Vector(4, -3, 0);

    REQUIRE(sum.x() == 7);
    REQUIRE(sum.y() == 1);
    REQUIRE(sum.z() == 0);
}

TEST_CASE("Vector add uses z", "[vector]") {
    Vector sum = Vector(3, 4, 1) + Vector(4, -3, 2);

    REQUIRE(sum.x() == 7);
    REQUIRE(sum.y() == 1);
    REQUIRE(sum.z() == 3);
}

TEST_CASE("Vector subtract", "[vector]") {
    Vector onThePlane = Vector(4, 5, 0) - Vector(1, 1, 0);
    REQUIRE(onThePlane.x() == 3);
    REQUIRE(onThePlane.y() == 4);
    REQUIRE(onThePlane.z() == 0);

    Vector withZ = Vector(4, 5, 6) - Vector(1, 1, 2);
    REQUIRE(withZ.x() == 3);
    REQUIRE(withZ.y() == 4);
    REQUIRE(withZ.z() == 4);
}

TEST_CASE("Scale with the number on the left", "[vector]") {
    Vector scaled = 2.0 * Vector(3, -4, 1);

    REQUIRE(scaled.x() == 6);
    REQUIRE(scaled.y() == -8);
    REQUIRE(scaled.z() == 2);
}

TEST_CASE("O + t * D gives the point on the ray at t", "[vector]") {
    Vector O(0, 8, 0);
    Vector D(3, -4, 0);
    double t = 2;

    Vector point = O + t * D;

    REQUIRE(point.x() == 6);
    REQUIRE(point.y() == 0);
    REQUIRE(point.z() == 0);
}

TEST_CASE("Vector dot product", "[vector]") {
    REQUIRE(Vector(3, 4, 0).dot(Vector(4, 3, 0)) == 24);
    REQUIRE(Vector(3, 4, 0).dot(Vector(4, -3, 0)) == 0);
    REQUIRE(Vector(3, 4, 12).dot(Vector(4, 3, 1)) == 36);
}

TEST_CASE("Vector length", "[vector]") {
    REQUIRE(Vector(3, -4, 0).length() == 5);
    REQUIRE(Vector(3, 4, 12).length() == 13);
}

TEST_CASE("normalised keeps the direction and gives length 1", "[vector]") {
    Vector unit = Vector(3, -4, 0).normalised();

    REQUIRE_THAT(unit.x(), Catch::Matchers::WithinAbs(0.6, 1e-9));
    REQUIRE_THAT(unit.y(), Catch::Matchers::WithinAbs(-0.8, 1e-9));
    REQUIRE_THAT(unit.z(), Catch::Matchers::WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(Vector(3, 4, 12).normalised().length(), Catch::Matchers::WithinAbs(1, 1e-9));
}
