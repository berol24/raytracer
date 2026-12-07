#include "render/trace.h"

Colour trace(const Ray& ray, const Scene& scene) {
    std::optional<Hit> hit = scene.nearestHit(ray);
    if (!hit) {
        return scene.background();
    }
    return hit->material->seenFrom(ray, *hit, scene, scene.reflectionLimit());
}
