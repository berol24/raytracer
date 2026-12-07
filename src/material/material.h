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

    // Lambert's law where the sun reaches the point, ambient times colour where it does not.
    virtual Colour seenFrom(const Ray& ray, const Hit& hit, const Scene& scene, int reflectionsLeft) const;
};
