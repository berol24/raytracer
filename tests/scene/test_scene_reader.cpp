#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <filesystem>
#include <optional>
#include <string>

#include "geometry/ray.h"
#include "render/trace.h"
#include "scene/scene_reader.h"
#include "test_helpers.h"

static std::string fixturePath(const std::string& filename) {
    return (std::filesystem::path(__FILE__).parent_path() / "fixtures" / filename).string();
}

TEST_CASE("a scene reader loads image, camera, lighting, and geometry", "[scene-reader]") {
    SceneData data = readScene(fixturePath("reflective_scene.json"));

    REQUIRE(data.width == 2);
    REQUIRE(data.height == 1);
    REQUIRE_THAT(data.scene.ambient(), Catch::Matchers::WithinAbs(0.1, tolerance));
    REQUIRE(data.scene.reflectionLimit() == 4);
    requireColoursEqual(data.scene.background(), Colour(0.45, 0.62, 0.85));
    requireVectorsEqual(data.scene.toLight(), Vector(0, 0, -1));

    Ray leftPixel = data.camera.rayThroughPixel(0, 0, data.width, data.height);
    Ray rightPixel = data.camera.rayThroughPixel(1, 0, data.width, data.height);
    requireVectorsEqual(leftPixel.origin(), Vector(0, 0, -1));
    requireVectorsEqual(leftPixel.at(1.0 / leftPixel.direction().z()), Vector(-0.5, 0, 0));
    requireVectorsEqual(rightPixel.at(1.0 / rightPixel.direction().z()), Vector(0.5, 0, 0));

    Ray primaryRay(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<Hit> sphereHit = data.scene.nearestHit(primaryRay);
    REQUIRE(sphereHit.has_value());
    requireVectorsEqual(sphereHit->point, Vector(0, 0, 4));
    requireVectorsEqual(sphereHit->normal, Vector(0, 0, -1));

    Ray floorRay(Vector(0, -2, 0), Vector(0, 1, 0));
    std::optional<Hit> planeHit = data.scene.nearestHit(floorRay);
    REQUIRE(planeHit.has_value());
    requireVectorsEqual(planeHit->point, Vector(0, -1, 0));
    requireVectorsEqual(planeHit->normal, Vector(0, 1, 0));
}

TEST_CASE("a scene reader builds reflective materials", "[scene-reader]") {
    SceneData data = readScene(fixturePath("reflective_scene.json"));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    // (ambient + n·l) × colour + reflectivity × sky, with n·l = 1.
    // (0.1 + 1) × (1, 0, 0) + 0.6 × (0.45, 0.62, 0.85) = (1.37, 0.372, 0.51).
    requireColoursEqual(trace(ray, data.scene), Colour(1.37, 0.372, 0.51));
}

TEST_CASE("a scene reader builds a plain material for zero reflectivity", "[scene-reader]") {
    SceneData data = readScene(fixturePath("matte_scene.json"));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    // n·l is 1, so the colour is (1, 0, 0) × (0.1 + 1).
    requireColoursEqual(trace(ray, data.scene), Colour(1.1, 0, 0));
}

TEST_CASE("a scene reader loads a mesh from an obj path beside the scene file", "[scene-reader]") {
    SceneData data = readScene(fixturePath("mesh_scene/scene.json"));
    Ray ray(Vector(0.2, 0.2, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = data.scene.nearestHit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0.2, 0.2, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material->colour(), Colour(0, 1, 0));

    Ray miss(Vector(2, 2, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(data.scene.nearestHit(miss).has_value());
}
