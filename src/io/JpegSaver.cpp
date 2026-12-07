#include "io/JpegSaver.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

namespace {
unsigned char toByte(double channel) {
    return static_cast<unsigned char>(std::clamp(std::round(channel * 255.0), 0.0, 255.0));
}
} // namespace

JpegSaver::JpegSaver()
    : _filepath("output.jpg"), _quality(90) {}

JpegSaver::JpegSaver(const std::string& filepath, int quality)
    : _filepath(filepath), _quality(std::clamp(quality, 1, 100)) {}

const std::string& JpegSaver::filepath() const {
    return _filepath;
}

void JpegSaver::setFilepath(const std::string& filepath) {
    _filepath = filepath;
}

int JpegSaver::quality() const {
    return _quality;
}

void JpegSaver::save(Image& image) {
    save(image, _filepath);
}

void JpegSaver::save(Image& image, const std::string& filepath) {
    unsigned int width = image.width();
    unsigned int height = image.height();

    std::vector<unsigned char> rawPixels;
    rawPixels.reserve(static_cast<size_t>(width) * height * 3);

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            Colour c = image.pixel(x, y);
            rawPixels.push_back(toByte(c.r()));
            rawPixels.push_back(toByte(c.g()));
            rawPixels.push_back(toByte(c.b()));
        }
    }

    int ok = stbi_write_jpg(
        filepath.c_str(),
        static_cast<int>(width),
        static_cast<int>(height),
        3,
        rawPixels.data(),
        _quality
    );
    if (!ok) {
        std::cerr << "Failed to write JPEG file: " << filepath << "\n";
    }
}
