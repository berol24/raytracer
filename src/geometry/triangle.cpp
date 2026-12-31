#include "geometry/triangle.h"

#include <utility>

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, std::unique_ptr<Material> material)
    : _a(a),
      _b(b),
      _c(c),
      _normal((b - a).cross(c - a).normalised()),
      _material(std::move(material)) {}

std::optional<Hit> Triangle::hit(const Ray& ray, double minT) const {
    Vector edge1 = _b - _a;
    Vector edge2 = _c - _a;
    Vector h = ray.direction().cross(edge2);
    double det = edge1.dot(h);
    if (det == 0.0) {
        return std::nullopt;
    }
    double f = 1.0 / det;
    Vector s = ray.origin() - _a;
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
    Vector normal = _normal;
    if (normal.dot(ray.direction()) > 0.0) {
        normal = (-1.0) * normal;
    }
    return Hit{t, ray.at(t), normal, _material.get()};
}
