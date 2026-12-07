#include <catch2/catch_test_macros.hpp>
#include <memory>
#include <string>
#include <vector>

#include "geometry/sphere.h"
#include "material/material.h"
#include "render/camera.h"
#include "scene/scene.h"
#include "test_helpers.h"

TEST_CASE("Camera ray through the screen centre", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    Ray ray = camera.rayThroughPixel(0, 0, 1, 1);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("Camera ray follows a 3-4-5 direction", "[camera]") {
    Camera camera(Vector(1, 2, -1), Vector(4, 6, -1), 2);
    Ray ray = camera.rayThroughPixel(0, 0, 1, 1);

    requireVectorsEqual(ray.origin(), Vector(1, 2, -1));
    requireVectorsEqual(ray.direction(), Vector(3, 4, 0));
}

TEST_CASE("the centre pixel looks straight ahead", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Ray ray = camera.rayThroughPixel(2, 1, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("the top right pixel has direction (2, 1, 1)", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Ray ray = camera.rayThroughPixel(4, 0, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(2, 1, 1));
}

TEST_CASE("the bottom left pixel has direction (-2, -1, 1)", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Ray ray = camera.rayThroughPixel(0, 2, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(-2, -1, 1));
}

TEST_CASE("render shades a red plus on black", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 6), 5, std::make_unique<Material>(Colour(1, 0, 0))));
    Image image = camera.render(scene, 5, 3);

    REQUIRE(image.width() == 5);
    REQUIRE(image.height() == 3);

    std::vector<std::string> expected = {
        "..#..",
        ".#O#.",
        "..#..",
    };

    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 5; ++column) {
            Colour colour(0, 0, 0);
            if (expected[row][column] == 'O') {
                colour = Colour(1, 0, 0);
            } else if (expected[row][column] == '#') {
                colour = Colour(0.8, 0, 0);
            }
            requireColoursEqual(image.pixel(column, row), colour);
        }
    }
}
