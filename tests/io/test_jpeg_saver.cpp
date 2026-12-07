#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <memory>
#include "io/ImageSaver.h"
#include "io/JpegSaver.h"
#include "render/Image.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

TEST_CASE("JpegSaver implements ImageSaver interface", "[io][jpeg]") {
    std::unique_ptr<ImageSaver> saver = std::make_unique<JpegSaver>();
    REQUIRE(saver != nullptr);

    Image image(8, 8);
    saver->save(image);
    REQUIRE(std::filesystem::exists("output.jpg"));
    std::filesystem::remove("output.jpg");
}

TEST_CASE("JpegSaver constructor and filepath accessors", "[io][jpeg]") {
    JpegSaver defaultSaver;
    REQUIRE(defaultSaver.filepath() == "output.jpg");

    JpegSaver customSaver("custom.jpg", 85);
    REQUIRE(customSaver.filepath() == "custom.jpg");
    REQUIRE(customSaver.quality() == 85);
}

TEST_CASE("JpegSaver writes a valid JPEG that can be read back", "[io][jpeg]") {
    const std::string testFile = "test_saver_output.jpg";
    std::filesystem::remove(testFile);

    const unsigned int width = 16;
    const unsigned int height = 16;
    Image image(width, height);

    // Paint left 8x16 block red and right 8x16 block green to match JPEG 8x8 MCU boundaries
    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            if (x < 8) {
                image.setPixel(x, y, Colour(1.0, 0.0, 0.0));
            } else {
                image.setPixel(x, y, Colour(0.0, 1.0, 0.0));
            }
        }
    }

    JpegSaver saver;
    saver.save(image, testFile);

    REQUIRE(std::filesystem::exists(testFile));

    int decodedWidth = 0;
    int decodedHeight = 0;
    int channels = 0;
    unsigned char* decoded = stbi_load(testFile.c_str(), &decodedWidth, &decodedHeight, &channels, 3);

    REQUIRE(decoded != nullptr);
    REQUIRE(decodedWidth == static_cast<int>(width));
    REQUIRE(decodedHeight == static_cast<int>(height));
    REQUIRE(channels == 3);

    // Check pixel inside red block at (2, 2)
    const size_t redIdx = (2 * width + 2) * 3;
    REQUIRE(decoded[redIdx] >= 220);
    REQUIRE(decoded[redIdx + 1] <= 35);
    REQUIRE(decoded[redIdx + 2] <= 35);

    // Check pixel inside green block at (13, 13)
    const size_t greenIdx = (13 * width + 13) * 3;
    REQUIRE(decoded[greenIdx] <= 35);
    REQUIRE(decoded[greenIdx + 1] >= 220);
    REQUIRE(decoded[greenIdx + 2] <= 35);

    stbi_image_free(decoded);
    std::filesystem::remove(testFile);
}
