#include <algorithm>
#include <cmath>
#include "environment.h"

#include "interval.h"
#include "vec3util.h"

color sky_gradient::value(const vec3& direction) const {
    vec3 unit_direction = direction.normalize();
    auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
}

color procedural_sky::value(const vec3& direction) const {
    vec3 d = direction.normalize();
    double y = d.y();

    color horizon(0.85, 0.92, 1.0), zenith(0.12, 0.35, 0.8), ground(0.75, 0.68, 0.55);
    color c;
    if (y >= 0) {
        double t = std::pow(y, 0.5);
        c = (1.0 - t) * horizon + t * zenith;
    } else {
        double t = std::min(1.0, -y * 4.0);
        c = (1.0 - t) * horizon + t * ground;
    }

    double cos_sun = d.x()*sun_dir.x() + d.y()*sun_dir.y() + d.z()*sun_dir.z();
    if (cos_sun > 0) {
        c = c + std::pow(cos_sun, 6.0) * 1.2 * color(1.0, 0.85, 0.6);
        if (cos_sun > 0.985) c = c + sun_intensity * color(1.0, 0.95, 0.85);
    }
    return c;
}

image_environment::image_environment(const std::string& filename, double intensity)
    : image(filename), intensity(intensity) {
    build_distribution();
}

color image_environment::value(const vec3& direction) const {
    if (image.height() <= 0) return color(1, 0, 1);

    double u, v;
    sphere_uv(direction.normalize(), u, v);

    const int w = image.width(), h = image.height();
    double x = u * w - 0.5;
    double y = (1.0 - v) * h - 0.5;
    int x0 = int(std::floor(x)), y0 = int(std::floor(y));
    double fx = x - x0, fy = y - y0;

    auto texel = [&](int i, int j) {
        i = ((i % w) + w) % w;
        auto p = image.pixel_data(i, j);
        return color(p[0], p[1], p[2]);
    };

    color c = (1 - fx) * (1 - fy) * texel(x0,     y0)
            +      fx  * (1 - fy) * texel(x0 + 1, y0)
            + (1 - fx) *      fy  * texel(x0,     y0 + 1)
            +      fx  *      fy  * texel(x0 + 1, y0 + 1);

    return c * intensity;
}

void image_environment::build_distribution() {
    const int w = image.width(), h = image.height();
    if (w <= 0 || h <= 0) return;

    weights.assign(size_t(w) * h, 0.0);
    conditional_cdf.assign(size_t(w) * h, 0.0);
    marginal_cdf.assign(h, 0.0);

    double running_total = 0;
    for (int j = 0; j < h; j++) {
        double v = 1.0 - (j + 0.5) / h;
        double sin_theta = std::sin(pi * v);

        double row_sum = 0;
        for (int i = 0; i < w; i++) {
            auto p = image.pixel_data(i, j);
            double lum = 0.2126 * p[0] + 0.7152 * p[1] + 0.0722 * p[2];
            double wgt = std::max(0.0, lum) * sin_theta;
            weights[size_t(j) * w + i] = wgt;
            row_sum += wgt;
            conditional_cdf[size_t(j) * w + i] = row_sum;
        }
        if (row_sum > 0)
            for (int i = 0; i < w; i++) conditional_cdf[size_t(j) * w + i] /= row_sum;

        running_total += row_sum;
        marginal_cdf[j] = running_total;
    }

    total_weight = running_total;
    if (total_weight > 0)
        for (int j = 0; j < h; j++) marginal_cdf[j] /= total_weight;
}

void image_environment::pixel_of(const vec3& direction, int& i, int& j, double& sin_theta) const {
    double u, v;
    sphere_uv(direction.normalize(), u, v);
    i = std::clamp(int(u * image.width()), 0, image.width() - 1);
    j = std::clamp(int((1.0 - v) * image.height()), 0, image.height() - 1);
    sin_theta = std::sin(pi * v);
}

double image_environment::pdf_value(const vec3& direction) const {
    if (total_weight <= 0) return 0;

    int i, j;
    double sin_theta;
    pixel_of(direction, i, j, sin_theta);
    if (sin_theta <= 0) return 0;

    double pixel_prob = weights[size_t(j) * image.width() + i] / total_weight;
    double pdf_uv = pixel_prob * image.width() * image.height();
    return pdf_uv / (2 * pi * pi * sin_theta);
}

vec3 image_environment::sample_direction() const {
    const int w = image.width(), h = image.height();

    auto row_it = std::upper_bound(marginal_cdf.begin(), marginal_cdf.end(), random_double());
    int j = std::min(int(row_it - marginal_cdf.begin()), h - 1);

    auto row_begin = conditional_cdf.begin() + size_t(j) * w;
    auto col_it = std::upper_bound(row_begin, row_begin + w, random_double());
    int i = std::min(int(col_it - row_begin), w - 1);

    double u = (i + random_double()) / w;
    double v = 1.0 - (j + random_double()) / h;
    double theta = v * pi;
    double phi = u * 2 * pi;

    return vec3(-std::cos(phi) * std::sin(theta),
                -std::cos(theta),
                 std::sin(phi) * std::sin(theta));
}
