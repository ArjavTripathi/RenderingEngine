#pragma once

#include "Color.h"
#include "perlin.h"
#include "rtw_image.h"

#include <memory>
#include <string>

class texture {
    public:
        virtual ~texture() = default;
        virtual color value(double u, double v, const point3& p) const = 0;
};

class solid_color : public texture {
    public:
        solid_color(const color& albedo) : albedo(albedo) {}
        solid_color(double red, double green, double blue) : albedo(color(red, green, blue)) {}

        color value(double u, double v, const point3& p) const override { return albedo; }

    private:
        color albedo;
};

class checker_texture : public texture {
    public:
        checker_texture(double scale, std::shared_ptr<texture> even, std::shared_ptr<texture> odd);
        checker_texture(double scale, const color& c1, const color& c2);

        color value(double u, double v, const point3& p) const override;

    private:
        double inv_scale;
        std::shared_ptr<texture> even;
        std::shared_ptr<texture> odd;
};

class image_texture : public texture {
    public:
        image_texture(const std::string& filename) : image(filename) {}

        color value(double u, double v, const point3& p) const override;

    private:
        rtw_image image;
};

class noise_texture : public texture {
    public:
        noise_texture(double scale, double feature_scale = 1.0)
            : scale(scale), feature_scale(feature_scale) {}

        color value(double u, double v, const point3& p) const override;

    private:
        perlin noise;
        double scale;
        double feature_scale;
};
