#include "geometry/plane.h"

#include <utility>

Plane::Plane(const Vector& point, const Vector& normal, std::unique_ptr<Material> material)
    : _point(point), _normal(normal.normalised()), _material(std::move(material)) {}

std::optional<Hit> Plane::hit(const Ray& ray, double minT) const {
    double nDotD = _normal.dot(ray.direction());
    if (nDotD == 0.0) {
        return std::nullopt;
    }
    double t = _normal.dot(_point - ray.origin()) / nDotD;
    if (t <= minT) {
        return std::nullopt;
    }
    return Hit{t, ray.at(t), _normal, _material.get()};
}
