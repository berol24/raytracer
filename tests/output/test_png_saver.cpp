#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <string>
#include <vector>

#include "lodepng.h"
#include "output/png_saver.h"

TEST_CASE("PngSaver writes RGB bytes row by row", "[png]") {
    Image image(2, 2);
    image.setPixel(0, 0, Colour(0.45, 0.62, 0.85));
    image.setPixel(1, 0, Colour(1, 0.5, 0));
    image.setPixel(1, 1, Colour(1.2, 0.5, -0.1));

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

    // 0.45×255 = 114.75, 0.62×255 = 158.1, 0.85×255 = 216.75, all truncated.
    // 0.5×255 = 127.5 truncates to 127. Above 1 becomes 255, below 0 becomes 0.
    const int expected[] = {114, 158, 216, 255, 127, 0, 0, 0, 0, 255, 127, 0};
    REQUIRE(decoded.size() == 12);
    for (int i = 0; i < 12; ++i) {
        REQUIRE(static_cast<int>(decoded[i]) == expected[i]);
    }
}
