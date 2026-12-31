#include "material/material.h"

#include <algorithm>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "scene/scene.h"

Material::Material(const Colour& colour) : _colour(colour) {}

Colour Material::colour() const { return _colour; }

Colour Material::shade(const Vector& normal, const Vector& toLight) const {
    double brightness = std::max(0.0, normal.dot(toLight));
    return brightness * _colour;
}

Colour Material::seenFrom(const Ray& ray, const Hit& hit, const Scene& scene, int reflectionsLeft) const {
    (void)ray;
    (void)reflectionsLeft;
    Vector toLight = scene.toLight();
    double brightness = std::max(0.0, hit.normal.dot(toLight));
    Ray shadowRay(hit.point + 1e-4 * hit.normal, toLight);
    if (brightness > 0.0 && !scene.nearestHit(shadowRay)) {
        return (scene.ambient() + brightness) * _colour;
    }
    return scene.ambient() * _colour;
}
