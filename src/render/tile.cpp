#include "render/tile.h"

#include <algorithm>
#include <cmath>

#include "geometry/ray.h"
#include "render/trace.h"

namespace {

unsigned char toByte(double value) {
    double clamped = std::min(std::max(value, 0.0), 1.0);
    return static_cast<unsigned char>(std::floor(clamped * 255.0));
}

} // namespace

std::vector<unsigned char> renderTile(const SceneData& data, int x, int y, int width, int height) {
    std::vector<unsigned char> pixels;
    pixels.reserve(static_cast<std::size_t>(width) * height * 3);
    for (int row = y; row < y + height; row++) {
        for (int column = x; column < x + width; column++) {
            Ray ray = data.camera.rayThroughPixel(column, row, data.width, data.height);
            Colour colour = trace(ray, data.scene);
            pixels.push_back(toByte(colour.r()));
            pixels.push_back(toByte(colour.g()));
            pixels.push_back(toByte(colour.b()));
        }
    }
    return pixels;
}
