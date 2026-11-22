#include <catch2/catch_test_macros.hpp>

#include "vector.h"

TEST_CASE("Vector add", "[vector]") {
    Vector sum = Vector(3, 4, 0).add(Vector(4, -3, 0));

    REQUIRE(sum.x() == 7);
    REQUIRE(sum.y() == 1);
    REQUIRE(sum.z() == 0);
}
