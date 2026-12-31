#pragma once

#include <memory>

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Triangle : public Shape {
private:
    Vector _a;
    Vector _b;
    Vector _c;
    Vector _normal;
    std::unique_ptr<Material> _material;

public:
    Triangle(const Vector& a, const Vector& b, const Vector& c, std::unique_ptr<Material> material);

    std::optional<Hit> hit(const Ray& ray, double minT = 0.0) const override;
};
