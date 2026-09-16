#include "Color.h"

#include <algorithm>
#include "interval.h"

void write_color(std::ostream& out, const color& pixel_color) {
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    static const interval intensity(0.000, 0.999);
    int rbyte = int(256 * intensity.clamp(r));
    int gbyte = int(256 * intensity.clamp(g));
    int bbyte = int(256 * intensity.clamp(b));

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

void write_color(unsigned char* dest, const color& pixel_color) {
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    static const interval intensity(0.000, 0.999);
    dest[0] = static_cast<unsigned char>(256 * intensity.clamp(r));
    dest[1] = static_cast<unsigned char>(256 * intensity.clamp(g));
    dest[2] = static_cast<unsigned char>(256 * intensity.clamp(b));
}


