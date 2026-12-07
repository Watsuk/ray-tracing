#pragma once

#include <string>
#include "io/ImageSaver.h"

class JpegSaver : public ImageSaver {
private:
    std::string _filepath;
    int _quality;

public:
    JpegSaver();
    explicit JpegSaver(const std::string& filepath, int quality = 90);

    using ImageSaver::save;
    void save(Image& image) override;
    void save(Image& image, const std::string& filepath) override;

    const std::string& filepath() const;
    void setFilepath(const std::string& filepath);
    int quality() const;
};
