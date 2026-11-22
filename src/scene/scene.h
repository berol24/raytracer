#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "geometry/ray.h"
#include "geometry/shape.h"
#include "math/vector.h"

class Scene {
private:
    Vector _toLight;
    std::vector<std::unique_ptr<Shape>> _shapes;

public:
    explicit Scene(const Vector& toLight);

    Vector toLight() const;
    void add(std::unique_ptr<Shape> shape);
    std::optional<Hit> nearestHit(const Ray& ray) const;
};
