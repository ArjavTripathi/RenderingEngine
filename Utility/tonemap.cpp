#include "tonemap.h"

#include <algorithm>
#include <cmath>

double luminance(const color& c) {
    return 0.2126 * c.x() + 0.7152 * c.y() + 0.0722 * c.z();
}

static double aces_channel(double x) {
    x *= 0.6;
    const double a = 2.51, b = 0.03, c = 2.43, d = 0.59, e = 0.14;
    return std::clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

color tone_map(const color& c, tone_mapper tm, double white_point) {
    switch (tm) {
        case tone_mapper::clamp:
            return c;

        case tone_mapper::reinhard: {
            double L = luminance(c);
            if (L <= 0) return color(0, 0, 0);
            double Lw2 = white_point * white_point;
            double Ld = L * (1 + L / Lw2) / (1 + L);
            return c * (Ld / L);
        }

        case tone_mapper::aces:
            return color(aces_channel(c.x()), aces_channel(c.y()), aces_channel(c.z()));
    }
    return c;
}

double gamma_encode(double linear, double gamma) {
    if (linear <= 0) return 0;

    if (gamma > 0) return std::pow(linear, 1.0 / gamma);

    if (linear <= 0.0031308) return 12.92 * linear;
    return 1.055 * std::pow(linear, 1.0 / 2.4) - 0.055;
}
