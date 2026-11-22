#pragma once

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Sphere : public Shape {
private:
    Vector _centre;
    double _radius;
    Material _material;

public:
    Sphere(const Vector& centre, double radius, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;
};
