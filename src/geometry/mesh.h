#pragma once

#include <memory>
#include <vector>

#include "geometry/obj_reader.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Mesh : public Shape {
private:
    std::vector<ObjTriangle> _triangles;
    Vector _low;
    Vector _high;
    std::unique_ptr<Material> _material;

public:
    Mesh(
        const Vector& position,
        const std::vector<ObjTriangle>& triangles,
        std::unique_ptr<Material> material);

    std::optional<Hit> hit(const Ray& ray, double minT = 0.0) const override;
};
