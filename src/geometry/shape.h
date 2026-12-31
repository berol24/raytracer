#pragma once

#include <optional>

#include "geometry/hit.h"
#include "geometry/ray.h"

class Shape {
public:
    virtual ~Shape() = default;

    // Every shape gives its nearest hit with t > minT and a unit normal, or nothing.
    virtual std::optional<Hit> hit(const Ray& ray, double minT = 0.0) const = 0;
};
