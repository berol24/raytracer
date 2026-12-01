#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <string>

#include "output/jpeg_saver.h"
#include "stb_image.h"

TEST_CASE("JpegSaver writes a JPEG that reads back close", "[jpeg]") {
    Image image(2, 2);
    image.setPixel(0, 0, Colour(1, 0, 0));
    image.setPixel(1, 0, Colour(1, 0, 0));
    image.setPixel(0, 1, Colour(1, 0, 0));
    image.setPixel(1, 1, Colour(1, 0, 0));

    const std::string path = "jpeg-saver-test.jpeg";
    JpegSaver saver;
    saver.save(image, path);

    int width = 0;
    int height = 0;
    int components = 0;
    unsigned char* decoded = stbi_load(path.c_str(), &width, &height, &components, 3);
    std::remove(path.c_str());

    REQUIRE(decoded != nullptr);
    REQUIRE(width == 2);
    REQUIRE(height == 2);

    // Quality 100 quantises the flat red (255, 0, 0) to (254, 0, 0).
    const int expected[] = {254, 0, 0};
    for (int pixel = 0; pixel < 4; ++pixel) {
        for (int channel = 0; channel < 3; ++channel) {
            REQUIRE(static_cast<int>(decoded[pixel * 3 + channel]) == expected[channel]);
        }
    }
    stbi_image_free(decoded);
}
