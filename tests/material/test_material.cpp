#include <catch2/catch_test_macros.hpp>

#include "material/material.h"
#include "test_helpers.h"

TEST_CASE("a surface facing the light returns its whole colour", "[material]") {
    Material material(Colour(1, 0.5, 0));

    requireColoursEqual(
        material.shade(Vector(0, 0, -1), Vector(0, 0, -1)),
        Colour(1, 0.5, 0));
}

TEST_CASE("a surface at an angle returns the cosine times its colour", "[material]") {
    Material material(Colour(1, 0.5, 0));

    requireColoursEqual(
        material.shade(Vector(0, 0, -1), Vector(0.6, 0, -0.8)),
        Colour(0.8, 0.4, 0));
}

TEST_CASE("a surface edge-on to the light is black", "[material]") {
    Material material(Colour(1, 0.5, 0));

    requireColoursEqual(
        material.shade(Vector(0, 0, -1), Vector(1, 0, 0)),
        Colour(0, 0, 0));
}

TEST_CASE("a surface facing away from the light is black, not negative", "[material]") {
    Material material(Colour(1, 0.5, 0));

    requireColoursEqual(
        material.shade(Vector(0, 0, -1), Vector(0, 0, 1)),
        Colour(0, 0, 0));
}
