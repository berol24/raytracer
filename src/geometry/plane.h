#pragma once

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Plane : public Shape {
private:
    Vector _point;
    Vector _normal;
    Material _material;

public:
    Plane(const Vector& point, const Vector& normal, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;
};
