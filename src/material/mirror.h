#pragma once

#include "material/material.h"

class Mirror : public Material {
private:
    double _reflectivity;

public:
    Mirror(const Colour& colour, double reflectivity);

    double reflectivity() const;

    Colour seenFrom(const Ray& ray, const Hit& hit, const Scene& scene, int reflectionsLeft) const override;
};
