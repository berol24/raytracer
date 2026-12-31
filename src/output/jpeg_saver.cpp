#include "output/jpeg_saver.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

#include "stb_image_write.h"

static unsigned char toByte(double value) {
    double clamped = std::min(std::max(value, 0.0), 1.0);
    return static_cast<unsigned char>(std::floor(clamped * 255.0));
}

void JpegSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes;
    for (int row = 0; row < image.height(); ++row) {
        for (int column = 0; column < image.width(); ++column) {
            Colour colour = image.pixel(column, row);
            bytes.push_back(toByte(colour.r()));
            bytes.push_back(toByte(colour.g()));
            bytes.push_back(toByte(colour.b()));
        }
    }

    // Above 90, stb keeps full chroma resolution and a quantisation step of 1.
    const int quality = 100;
    int ok = stbi_write_jpg(
        path.c_str(),
        image.width(),
        image.height(),
        3,
        bytes.data(),
        quality);
    if (ok == 0) {
        throw std::runtime_error("could not write JPEG file");
    }
}
