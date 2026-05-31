#include "image.h"

// STB_IMAGE_IMPLEMENTATION must be defined in exactly one .cpp file
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <algorithm>
#include <cctype>

Image::Image(int w, int h, int c)
    : width(w), height(h), channels(c), data(w * h * c, 0)
{
}

bool Image::load(const std::string& path) {
    // last arg 0 = preserve original channel count from file
    unsigned char* raw = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if (raw == nullptr) {
        std::cerr << "Failed to load image: " << path << std::endl;
        std::cerr << "Reason: " << stbi_failure_reason() << std::endl;
        return false;
    }

    size_t total_bytes = static_cast<size_t>(width) * height * channels;
    data.assign(raw, raw + total_bytes);

    // stb_image allocates via malloc, must be freed with stbi_image_free
    stbi_image_free(raw);

    std::cout << "Loaded: " << path
              << " (" << width << "x" << height
              << ", " << channels << " channels)" << std::endl;
    return true;
}

bool Image::save(const std::string& path) const {
    size_t dot_pos = path.find_last_of('.');
    if (dot_pos == std::string::npos) {
        std::cerr << "No file extension in: " << path << std::endl;
        return false;
    }

    std::string ext = path.substr(dot_pos + 1);
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    int result = 0;

    if (ext == "png") {
        // last arg = stride (bytes per row)
        result = stbi_write_png(path.c_str(), width, height, channels,
                                data.data(), width * channels);
    } else if (ext == "jpg" || ext == "jpeg") {
        // last arg = quality (1-100)
        result = stbi_write_jpg(path.c_str(), width, height, channels,
                                data.data(), 90);
    } else if (ext == "bmp") {
        result = stbi_write_bmp(path.c_str(), width, height, channels,
                                data.data());
    } else {
        std::cerr << "Unsupported format: " << ext << std::endl;
        return false;
    }

    if (result == 0) {
        std::cerr << "Failed to write image: " << path << std::endl;
        return false;
    }

    std::cout << "Saved: " << path << std::endl;
    return true;
}
