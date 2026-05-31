#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <string>
#include <vector>

class Image {
public:
    int width = 0;
    int height = 0;
    int channels = 0;

    std::vector<unsigned char> data;

    Image() = default;
    Image(int w, int h, int c);

    bool load(const std::string& path);
    bool save(const std::string& path) const;

    unsigned char& at(int x, int y, int c) {
        return data[(y * width + x) * channels + c];
    }

    const unsigned char& at(int x, int y, int c) const {
        return data[(y * width + x) * channels + c];
    }
};

#endif // IMAGE_HPP
