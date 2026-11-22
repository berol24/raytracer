#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <string>
#include <vector>

#include "lodepng.h"
#include "output/png_saver.h"

TEST_CASE("PngSaver writes RGB bytes row by row", "[png]") {
    Image image(2, 2);
    image.setPixel(1, 0, Colour(1, 0.5, 0));

    const std::string path = "png-saver-test.png";
    PngSaver saver;
    saver.save(image, path);

    std::vector<unsigned char> decoded;
    unsigned width = 0;
    unsigned height = 0;
    unsigned error = lodepng::decode(decoded, width, height, path, LCT_RGB);
    std::remove(path.c_str());

    REQUIRE(error == 0);
    REQUIRE(width == 2);
    REQUIRE(height == 2);

    const int expected[] = {0, 0, 0, 255, 128, 0, 0, 0, 0, 0, 0, 0};
    REQUIRE(decoded.size() == 12);
    for (int i = 0; i < 12; ++i) {
        REQUIRE(static_cast<int>(decoded[i]) == expected[i]);
    }
}
