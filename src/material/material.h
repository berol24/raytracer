#pragma once

#include "colour/colour.h"
#include "math/vector.h"

class Scene;
class Ray;
struct Hit;

class Material {
private:
    Colour _colour;

public:
    explicit Material(const Colour& colour);
    virtual ~Material() = default;

    Colour colour() const;

    // normal and toLight must be unit vectors.
    Colour shade(const Vector& normal, const Vector& toLight) const;

    // Where the sun reaches the point: colour times (ambient + n·l).
    // In shadow, or facing away from the sun: colour times ambient.
    virtual Colour seenFrom(const Ray& ray, const Hit& hit, const Scene& scene, int reflectionsLeft) const;
};
