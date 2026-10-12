#pragma once

#include "Color.h"
#include "rtw_image.h"

#include <string>

// Light arriving from "infinitely far away" for rays that escape the scene.
class environment {
    public:
        virtual ~environment() = default;
        virtual color value(const vec3& direction) const = 0;
};

// The white-to-blue sky gradient from the book.
class sky_gradient : public environment {
    public:
        color value(const vec3& direction) const override;
};

// Daytime sky: blue zenith fading to a hazy horizon, a warm sun with glow, and a sandy haze below.
class procedural_sky : public environment {
    public:
        procedural_sky(const vec3& sun_direction, double sun_intensity = 25.0)
            : sun_dir(sun_direction.normalize()), sun_intensity(sun_intensity) {}
        color value(const vec3& direction) const override;

    private:
        vec3 sun_dir;
        double sun_intensity;
};

class solid_environment : public environment {
    public:
        solid_environment(const color& c) : c(c) {}
        color value(const vec3& direction) const override { return c; }

    private:
        color c;
};

// Equirectangular (lat-long) image; works with LDR images and Radiance .hdr files.
class image_environment : public environment {
    public:
        image_environment(const std::string& filename, double intensity = 1.0)
            : image(filename), intensity(intensity) {}
        color value(const vec3& direction) const override;

    private:
        rtw_image image;
        double intensity;
};
