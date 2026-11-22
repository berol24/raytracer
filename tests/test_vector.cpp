#include <catch2/catch_test_macros.hpp>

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
