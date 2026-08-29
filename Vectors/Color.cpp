#include "Color.h"

#include <algorithm>

void write_color(unsigned char* pixel, const color& pixel_color) {
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    r = std::clamp(r, 0.0, 0.999);
    g = std::clamp(g, 0.0, 0.999);
    b = std::clamp(b, 0.0, 0.999);

    pixel[0] = static_cast<unsigned char>(256 * r);
    pixel[1] = static_cast<unsigned char>(256 * g);
    pixel[2] = static_cast<unsigned char>(256 * b);
}


