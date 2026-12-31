#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include "geometry/obj_reader.h"
#include "test_helpers.h"

static std::string fixturePath(const std::string& filename) {
    return (std::filesystem::path(__FILE__).parent_path() / "fixtures" / filename).string();
}

TEST_CASE("an obj file with one quad and one slashed face becomes three triangles", "[obj-reader]") {
    std::vector<ObjTriangle> triangles = readObj(fixturePath("quad_and_triangle.obj"));

    REQUIRE(triangles.size() == 3);

    requireVectorsEqual(triangles[0].a, Vector(0, 0, 0));
    requireVectorsEqual(triangles[0].b, Vector(1, 0, 0));
    requireVectorsEqual(triangles[0].c, Vector(1, 1, 0));

    requireVectorsEqual(triangles[1].a, Vector(0, 0, 0));
    requireVectorsEqual(triangles[1].b, Vector(1, 1, 0));
    requireVectorsEqual(triangles[1].c, Vector(0, 1, 0));

    requireVectorsEqual(triangles[2].a, Vector(0, 0, 0));
    requireVectorsEqual(triangles[2].b, Vector(1, 0, 0));
    requireVectorsEqual(triangles[2].c, Vector(1, 1, 0));
}

TEST_CASE("a face of five vertices is a fan of three triangles", "[obj-reader]") {
    std::string text =
        "v 0 0 0\n"
        "v 1 0 0\n"
        "v 1 1 0\n"
        "v 0.5 1.5 0\n"
        "v 0 1 0\n"
        "f 1 2 3 4 5\n";
    std::vector<ObjTriangle> triangles = readObjText(text);
    REQUIRE(triangles.size() == 3);
    requireVectorsEqual(triangles[2].c, Vector(0, 1, 0));
}

TEST_CASE("a negative index counts back from the last vertex read", "[obj-reader]") {
    std::string text =
        "v 0 0 0\n"
        "v 1 0 0\n"
        "v 0 1 0\n"
        "f -3 -2 -1\n";
    std::vector<ObjTriangle> triangles = readObjText(text);
    REQUIRE(triangles.size() == 1);
    requireVectorsEqual(triangles[0].a, Vector(0, 0, 0));
    requireVectorsEqual(triangles[0].b, Vector(1, 0, 0));
    requireVectorsEqual(triangles[0].c, Vector(0, 1, 0));
}

TEST_CASE("a face index that names no vertex is refused", "[obj-reader]") {
    REQUIRE_THROWS_AS(readObjText("v 0 0 0\nf 1 2 3\n"), std::runtime_error);
}
