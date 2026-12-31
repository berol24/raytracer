#include "render/camera.h"
#include "render/trace.h"

Camera::Camera(const Vector& eye, const Vector& screenCentre, double screenWidth)
    : _eye(eye), _screenCentre(screenCentre), _screenWidth(screenWidth) {}

Ray Camera::rayThroughPixel(int column, int row, int width, int height) const {
    Vector forward = (_screenCentre - _eye).normalised();
    Vector right = Vector(0, 1, 0).cross(forward).normalised();
    Vector screenUp = forward.cross(right);

    double pixelSize = _screenWidth / width;
    double u = (column + 0.5 - width / 2.0) * pixelSize;
    double v = (height / 2.0 - row - 0.5) * pixelSize;
    Vector direction = (_screenCentre + u * right + v * screenUp - _eye).normalised();
    return Ray(_eye, direction);
}

Image Camera::render(const Scene& scene, int width, int height) const {
    Image image(width, height);
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            Ray ray = rayThroughPixel(column, row, width, height);
            image.setPixel(column, row, trace(ray, scene));
        }
    }
    return image;
}
