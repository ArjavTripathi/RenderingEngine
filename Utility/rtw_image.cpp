#include "rtw_image.h"

#include <algorithm>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

rtw_image::rtw_image(const std::string& filename) {
    if (!load(filename)) {
        std::cerr << "ERROR: Could not load image file '" << filename << "'.\n";
    }
}

rtw_image::~rtw_image() {
    stbi_image_free(data);
}

bool rtw_image::load(const std::string& filename) {
    stbi_image_free(data);
    int n = 3;
    data = stbi_loadf(filename.c_str(), &image_width, &image_height, &n, 3);
    return data != nullptr;
}

const float* rtw_image::pixel_data(int x, int y) const {
    static const float magenta[] = {1.0f, 0.0f, 1.0f};
    if (data == nullptr) return magenta;

    x = std::clamp(x, 0, image_width - 1);
    y = std::clamp(y, 0, image_height - 1);
    return data + (y * image_width + x) * 3;
}
