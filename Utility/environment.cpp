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
        c = c + std::pow(cos_sun, 6.0) * 1.2 * color(1.0, 0.85, 0.6);   // glow
        if (cos_sun > 0.985) c = c + sun_intensity * color(1.0, 0.95, 0.85); // disk
    }
    return c;
}

color image_environment::value(const vec3& direction) const {
    if (image.height() <= 0) return color(1, 0, 1);

    double u, v;
    sphere_uv(direction.normalize(), u, v);

    auto i = int(u * image.width());
    auto j = int((1.0 - v) * image.height()); // v=1 is straight up = top row
    auto pixel = image.pixel_data(i, j);

    return color(pixel[0], pixel[1], pixel[2]) * intensity;
}
