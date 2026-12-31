#include <catch2/catch_test_macros.hpp>

#include <vector>

#include "farm/picture.h"

namespace {

Picture counting() {
    Picture image(4, 3);
    std::vector<unsigned char> pixels;
    for (int i = 0; i < 4 * 3 * 3; i++) {
        pixels.push_back(static_cast<unsigned char>(i));
    }
    image.paste(0, 0, 4, 3, pixels);
    return image;
}

}

TEST_CASE("A tile's pixels are copied row by row", "[picture]") {
    std::vector<unsigned char> expected = {15, 16, 17, 18, 19, 20, 27, 28, 29, 30, 31, 32};
    REQUIRE(counting().copy(1, 1, 2, 2) == expected);
}

TEST_CASE("A tile pasted goes back where it was copied from", "[picture]") {
    Picture source = counting();
    Picture copy(4, 3);
    copy.paste(1, 1, 2, 2, source.copy(1, 1, 2, 2));
    REQUIRE(copy.copy(1, 1, 2, 2) == source.copy(1, 1, 2, 2));
    REQUIRE(copy.copy(0, 0, 1, 1) == std::vector<unsigned char>{0, 0, 0});
}

TEST_CASE("A rectangle outside the image is refused", "[picture]") {
    REQUIRE_THROWS(counting().copy(3, 0, 2, 1));
    REQUIRE_THROWS(Picture(4, 3).paste(0, 0, 2, 2, {1, 2, 3}));
}

TEST_CASE("An image saved as PNG reads back the same", "[picture]") {
    counting().save("test_picture.png");
    REQUIRE(Picture::load("test_picture.png").copy(0, 0, 4, 3) == counting().copy(0, 0, 4, 3));
}
