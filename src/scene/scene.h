#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "math/vector.h"

class Scene {
private:
    Vector _toLight;
    double _ambient = 0.0;
    int _reflectionLimit = 0;
    Colour _background = Colour(0, 0, 0);
    std::vector<std::unique_ptr<Shape>> _shapes;

public:
    explicit Scene(const Vector& toLight);

    Vector toLight() const;
    double ambient() const;
    void setAmbient(double ambient);
    int reflectionLimit() const;
    void setReflectionLimit(int reflectionLimit);
    Colour background() const;
    void setBackground(const Colour& background);
    void add(std::unique_ptr<Shape> shape);
    std::optional<Hit> nearestHit(const Ray& ray, double minT = 0.0) const;
};
