#pragma once

#include <memory>

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Plane : public Shape {
private:
    Vector _point;
    Vector _normal;
    std::unique_ptr<Material> _material;

public:
    Plane(const Vector& point, const Vector& normal, std::unique_ptr<Material> material);

    std::optional<Hit> hit(const Ray& ray, double minT = 0.0) const override;
};
