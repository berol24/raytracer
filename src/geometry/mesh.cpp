#include "geometry/mesh.h"

#include <optional>
#include <utility>

namespace {

std::optional<Hit> hitTriangle(const ObjTriangle& triangle, const Ray& ray, const Material* material) {
    Vector edge1 = triangle.b - triangle.a;
    Vector edge2 = triangle.c - triangle.a;
    Vector h = ray.direction().cross(edge2);
    double det = edge1.dot(h);
    if (det == 0.0) {
        return std::nullopt;
    }
    double f = 1.0 / det;
    Vector s = ray.origin() - triangle.a;
    double u = f * s.dot(h);
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }
    Vector q = s.cross(edge1);
    double v = f * ray.direction().dot(q);
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }
    double t = f * edge2.dot(q);
    if (t <= 0.0) {
        return std::nullopt;
    }
    Vector normal = edge1.cross(edge2).normalised();
    if (normal.dot(ray.direction()) > 0.0) {
        normal = (-1.0) * normal;
    }
    return Hit{t, ray.at(t), normal, material};
}

}

Mesh::Mesh(
    const Vector& position,
    const std::vector<ObjTriangle>& triangles,
    std::unique_ptr<Material> material)
    : _material(std::move(material)) {
    for (const ObjTriangle& triangle : triangles) {
        _triangles.push_back(ObjTriangle{
            triangle.a + position, triangle.b + position, triangle.c + position});
    }
}

std::optional<Hit> Mesh::hit(const Ray& ray) const {
    std::optional<Hit> nearest;
    for (const ObjTriangle& triangle : _triangles) {
        std::optional<Hit> hit = hitTriangle(triangle, ray, _material.get());
        if (hit.has_value() && (!nearest.has_value() || hit->t < nearest->t)) {
            nearest = hit;
        }
    }
    return nearest;
}
