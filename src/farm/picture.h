#pragma once

#include <string>
#include <vector>

// An image as bytes: 8-bit red, green and blue, row by row from the top left.
// The raytracer's own Image keeps colours as numbers. This one holds the
// bytes a controller sends to a worker and pastes back.
class Picture {
public:
    Picture(int width, int height);

    static Picture load(const std::string& path);
    void save(const std::string& path) const;

    int width() const;
    int height() const;

    std::vector<unsigned char> copy(int x, int y, int width, int height) const;
    void paste(int x, int y, int width, int height, const std::vector<unsigned char>& pixels);

private:
    int _width;
    int _height;
    std::vector<unsigned char> _pixels;
};
