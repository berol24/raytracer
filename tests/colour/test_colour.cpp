#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "test_helpers.h"

TEST_CASE("Colour gives back r, g and b", "[colour]") {
    Colour colour(1, 0.5, 0);

    REQUIRE(colour.r() == 1);
    REQUIRE(colour.g() == 0.5);
    REQUIRE(colour.b() == 0);
}

TEST_CASE("a number times a colour scales each component", "[colour]") {
    requireColoursEqual(0.5 * Colour(1, 0.5, 0), Colour(0.5, 0.25, 0));
}

TEST_CASE("adding two colours adds each component", "[colour]") {
    requireColoursEqual(Colour(1, 0, 0) + Colour(0, 0, 1), Colour(1, 0, 1));
}
