#include <catch2/catch_test_macros.hpp>
#include <filesystem>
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
