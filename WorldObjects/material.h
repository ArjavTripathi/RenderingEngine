#pragma once

#include "Color.h"
#include "Ray.h"
#include "texture.h"

#include <memory>

class hitRecord;

class material {
    public:
        virtual ~material() = default;

        virtual bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const = 0;
};

class lambertian : public material {
    public:
        lambertian(const color& albedo) : tex(std::make_shared<solid_color>(albedo)) {}
        lambertian(std::shared_ptr<texture> tex) : tex(tex) {}

        bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const override;

    private:
        std::shared_ptr<texture> tex;
};

class metal : public material {
    public:
        metal(const color& albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

        bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const override;

    private:
        color albedo;
        double fuzz;
};

class dielectric : public material {
    public:
        dielectric(double refraction_index) : refraction_index(refraction_index) {}

        bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const override;

    private:
        // Refractive index in vacuum or air, or the ratio of the material's
        // refractive index over the refractive index of the enclosing media.
        double refraction_index;

        static double reflectance(double cosine, double refraction_index);
};
