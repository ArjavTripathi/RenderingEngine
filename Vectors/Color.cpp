#include "Color.h"

#include <algorithm>
#include "interval.h"

#include <cmath>

double linear_to_gamma(double linear_component) {
    return linear_component > 0 ? std::sqrt(linear_component) : 0;
}

static void to_bytes(const color& pixel_color, int& rbyte, int& gbyte, int& bbyte) {
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    if (r != r) r = 0.0;
    if (g != g) g = 0.0;
    if (b != b) b = 0.0;

    r = linear_to_gamma(r);
    g = linear_to_gamma(g);
    b = linear_to_gamma(b);

    static const interval intensity(0.000, 0.999);
    rbyte = int(256 * intensity.clamp(r));
    gbyte = int(256 * intensity.clamp(g));
    bbyte = int(256 * intensity.clamp(b));
}

void write_color(unsigned char* out, const color& pixel_color) {
    int rbyte, gbyte, bbyte;
    to_bytes(pixel_color, rbyte, gbyte, bbyte);
    out[0] = (unsigned char)rbyte;
    out[1] = (unsigned char)gbyte;
    out[2] = (unsigned char)bbyte;
}

void write_color(std::ostream& out, const color& pixel_color) {
    int rbyte, gbyte, bbyte;
    to_bytes(pixel_color, rbyte, gbyte, bbyte);

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}
