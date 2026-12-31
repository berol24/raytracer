#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>
#include <optional>
#include <vector>

#include "geometry/mesh.h"
#include "geometry/obj_reader.h"
#include "geometry/ray.h"
#include "material/material.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("a ray through the mesh hits the triangle moved by its position", "[mesh]") {
    std::vector<ObjTriangle> triangles{
        ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0)}};
    Mesh mesh(Vector(0, 0, 5), triangles, std::make_unique<Material>(Colour(0, 1, 0)));
    Ray ray(Vector(0.2, 0.2, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = mesh.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0.2, 0.2, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material->colour(), Colour(0, 1, 0));
}

TEST_CASE("a ray outside the mesh misses", "[mesh]") {
    std::vector<ObjTriangle> triangles{
        ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0)}};
    Mesh mesh(Vector(0, 0, 5), triangles, std::make_unique<Material>(Colour(0, 1, 0)));
    Ray ray(Vector(2, 2, -1), Vector(0, 0, 1));

    REQUIRE_FALSE(mesh.hit(ray).has_value());
}

TEST_CASE("a ray that misses the mesh box misses the mesh", "[mesh]") {
    std::vector<ObjTriangle> triangles{
        ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0)}};
    Mesh mesh(Vector(0, 0, 5), triangles, std::make_unique<Material>(Colour(0, 1, 0)));
    Ray ray(Vector(5, 5, -1), Vector(0, 0, 1));

    REQUIRE_FALSE(mesh.hit(ray).has_value());
}

TEST_CASE("a mesh turns its normal towards the ray", "[mesh]") {
    std::vector<ObjTriangle> triangles{
        ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0)}};
    Mesh mesh(Vector(0, 0, 5), triangles, std::make_unique<Material>(Colour(0, 1, 0)));
    Ray ray(Vector(0.2, 0.2, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = mesh.hit(ray);
    REQUIRE(hit.has_value());
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
}

TEST_CASE("a ray through the diagonal of two triangles hits the mesh", "[mesh]") {
    std::vector<ObjTriangle> triangles{
        ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(1, 1, 0)},
        ObjTriangle{Vector(0, 0, 0), Vector(1, 1, 0), Vector(0, 1, 0)}};
    Mesh mesh(Vector(0, 0, 5), triangles, std::make_unique<Material>(Colour(0, 1, 0)));
    Ray ray(Vector(0.5, 0.5, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = mesh.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0.5, 0.5, 5));
}

TEST_CASE("a ray on the shared edge of two triangles hits the mesh", "[mesh]") {
    std::vector<ObjTriangle> triangles{
        ObjTriangle{
            Vector(-1, -1, -1), Vector(-1, 1, -1), Vector(1, 1, -1)},
        ObjTriangle{
            Vector(-1, -1, -1), Vector(1, 1, -1), Vector(1, -1, -1)}};
    Mesh mesh(Vector(2.7, 0, 8), triangles, std::make_unique<Material>(Colour(0, 1, 0)));
    Ray ray(
        Vector(1.4546684709066307, -1, 4.1962110960757775),
        Vector(0.26506998279942789, 0.18222020212909507, 0.94685463623237487));

    std::optional<Hit> hit = mesh.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2.9611608758454904, tolerance));
    requireVectorsEqual(hit->point, Vector(2.2395833333333335, -0.4604166666666666, 7));
}

TEST_CASE("a ray from the other side hits the mesh", "[mesh]") {
    std::vector<ObjTriangle> triangles{
        ObjTriangle{Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0)}};
    Mesh mesh(Vector(0, 0, 5), triangles, std::make_unique<Material>(Colour(0, 1, 0)));
    Ray ray(Vector(0.2, 0.2, 11), Vector(0, 0, -1));

    std::optional<Hit> hit = mesh.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0.2, 0.2, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, 1));
}
