#pragma once

#include "colour/colour.h"
#include "math/vector.h"

class Material {
private:
    Colour _colour;

public:
    explicit Material(const Colour& colour);
    virtual ~Material() = default;

    Colour colour() const;

    // normal and toLight must be unit vectors.
    Colour shade(const Vector& normal, const Vector& toLight) const;
};
