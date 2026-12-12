#include "texture.h"

#include <cmath>

#include "interval.h"

checker_texture::checker_texture(double scale, std::shared_ptr<texture> even, std::shared_ptr<texture> odd)
    : inv_scale(1.0 / scale), even(even), odd(odd) {}

checker_texture::checker_texture(double scale, const color& c1, const color& c2)
    : checker_texture(scale, std::make_shared<solid_color>(c1), std::make_shared<solid_color>(c2)) {}

color checker_texture::value(double u, double v, const point3& p) const {
    auto xInteger = int(std::floor(inv_scale * p.x()));
    auto yInteger = int(std::floor(inv_scale * p.y()));
    auto zInteger = int(std::floor(inv_scale * p.z()));

    bool isEven = (xInteger + yInteger + zInteger) % 2 == 0;
    return isEven ? even->value(u, v, p) : odd->value(u, v, p);
}

color image_texture::value(double u, double v, const point3& p) const {
    if (image.height() <= 0) return color(0, 1, 1);

    u = interval(0, 1).clamp(u);
    v = 1.0 - interval(0, 1).clamp(v);

    auto i = int(u * image.width());
    auto j = int(v * image.height());
    auto pixel = image.pixel_data(i, j);

    return color(pixel[0], pixel[1], pixel[2]);
}

color noise_texture::value(double, double, const point3& p) const {
    return color(.5, .5, .5) * (1 + std::sin(scale * p.z() + 10 * noise.turb(p * feature_scale, 7)));
}
