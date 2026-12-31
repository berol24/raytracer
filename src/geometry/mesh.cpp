#include "geometry/mesh.h"

#include <algorithm>
#include <optional>
#include <utility>

namespace {

std::optional<Hit> hitTriangle(
    const ObjTriangle& triangle, const Ray& ray, const Material* material, double minT) {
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
    if (u < -1e-12 || u > 1.0 + 1e-12) {
        return std::nullopt;
    }
    Vector q = s.cross(edge1);
    double v = f * ray.direction().dot(q);
    if (v < -1e-12 || u + v > 1.0 + 1e-12) {
        return std::nullopt;
    }
    double t = f * edge2.dot(q);
    if (t <= minT) {
        return std::nullopt;
    }
    Vector normal = edge1.cross(edge2).normalised();
    if (normal.dot(ray.direction()) > 0.0) {
        normal = (-1.0) * normal;
    }
    return Hit{t, ray.at(t), normal, material};
}

void grow(Vector& low, Vector& high, const Vector& point) {
    low = Vector(
        std::min(low.x(), point.x()),
        std::min(low.y(), point.y()),
        std::min(low.z(), point.z()));
    high = Vector(
        std::max(high.x(), point.x()),
        std::max(high.y(), point.y()),
        std::max(high.z(), point.z()));
}

bool hitsSlab(double origin, double direction, double low, double high, double& tMin, double& tMax) {
    if (direction == 0.0) {
        return origin >= low && origin <= high;
    }
    double t1 = (low - origin) / direction;
    double t2 = (high - origin) / direction;
    if (t1 > t2) {
        double swap = t1;
        t1 = t2;
        t2 = swap;
    }
    if (t1 > tMin) {
        tMin = t1;
    }
    if (t2 < tMax) {
        tMax = t2;
    }
    return tMin <= tMax;
}

bool hitsBox(const Ray& ray, const Vector& low, const Vector& high) {
    double tMin = 0.0;
    double tMax = 1e300;
    if (!hitsSlab(ray.origin().x(), ray.direction().x(), low.x(), high.x(), tMin, tMax)) {
        return false;
    }
    if (!hitsSlab(ray.origin().y(), ray.direction().y(), low.y(), high.y(), tMin, tMax)) {
        return false;
    }
    if (!hitsSlab(ray.origin().z(), ray.direction().z(), low.z(), high.z(), tMin, tMax)) {
        return false;
    }
    return tMax > 0.0;
}

}

Mesh::Mesh(
    const Vector& position,
    const std::vector<ObjTriangle>& triangles,
    std::unique_ptr<Material> material)
    : _low(position), _high(position), _material(std::move(material)) {
    bool first = true;
    for (const ObjTriangle& triangle : triangles) {
        ObjTriangle moved{
            triangle.a + position, triangle.b + position, triangle.c + position};
        _triangles.push_back(moved);
        if (first) {
            _low = moved.a;
            _high = moved.a;
            first = false;
        }
        grow(_low, _high, moved.a);
        grow(_low, _high, moved.b);
        grow(_low, _high, moved.c);
    }
}

std::optional<Hit> Mesh::hit(const Ray& ray, double minT) const {
    if (_triangles.empty() || !hitsBox(ray, _low, _high)) {
        return std::nullopt;
    }
    std::optional<Hit> nearest;
    for (const ObjTriangle& triangle : _triangles) {
        std::optional<Hit> hit = hitTriangle(triangle, ray, _material.get(), minT);
        if (hit.has_value() && (!nearest.has_value() || hit->t < nearest->t)) {
            nearest = hit;
        }
    }
    return nearest;
}
