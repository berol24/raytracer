#pragma once

#include <memory>

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Sphere : public Shape {
private:
    Vector _centre;
    double _radius;
    std::unique_ptr<Material> _material;

public:
    Sphere(const Vector& centre, double radius, std::unique_ptr<Material> material);

    std::optional<Hit> hit(const Ray& ray, double minT = 0.0) const override;
};
