#include "material/mirror.h"

#include <optional>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "scene/scene.h"

Mirror::Mirror(const Colour& colour, double reflectivity)
    : Material(colour), _reflectivity(reflectivity) {}

double Mirror::reflectivity() const { return _reflectivity; }

Colour Mirror::seenFrom(const Ray& ray, const Hit& hit, const Scene& scene, int reflectionsLeft) const {
    Colour local = Material::seenFrom(ray, hit, scene, reflectionsLeft);
    if (reflectionsLeft <= 0) {
        return local;
    }

    Vector incoming = ray.direction();
    Vector normal = hit.normal;
    Vector reflectedDirection = incoming - 2.0 * incoming.dot(normal) * normal;
    Ray reflectedRay(hit.point + 1e-4 * normal, reflectedDirection);

    std::optional<Hit> reflectedHit = scene.nearestHit(reflectedRay);
    Colour reflected = reflectedHit
        ? reflectedHit->material->seenFrom(reflectedRay, *reflectedHit, scene, reflectionsLeft - 1)
        : scene.background();

    return (1.0 - _reflectivity) * local + _reflectivity * reflected;
}
