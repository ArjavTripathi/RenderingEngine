#pragma once

#include "Color.h"
#include "Ray.h"
#include "pdf.h"
#include "texture.h"

#include <memory>

class hitRecord;

class scatter_record {
    public:
        color attenuation;
        std::shared_ptr<pdf> pdf_ptr;
        bool skip_pdf = false;
        ray skip_pdf_ray;
};

class material {
    public:
        virtual ~material() = default;

        virtual bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const = 0;

        virtual bool scatter(const ray& r_in, const hitRecord& rec, scatter_record& srec) const {
            srec.pdf_ptr = nullptr;
            srec.skip_pdf = true;
            return scatter(r_in, rec, srec.attenuation, srec.skip_pdf_ray);
        }

        virtual double scattering_pdf(const ray&, const hitRecord&, const ray&) const {
            return 0;
        }

        virtual color brdf_cos(const ray& r_in, const hitRecord& rec, const scatter_record& srec,
                               const ray& scattered) const {
            return srec.attenuation * scattering_pdf(r_in, rec, scattered);
        }

        virtual color emitted(double u, double v, const point3& p) const {
            (void)u; (void)v; (void)p;
            return color(0, 0, 0);
        }
};

class lambertian : public material {
    public:
        lambertian(const color& albedo) : tex(std::make_shared<solid_color>(albedo)) {}
        lambertian(std::shared_ptr<texture> tex) : tex(tex) {}

        bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const override;
        bool scatter(const ray& r_in, const hitRecord& rec, scatter_record& srec) const override;
        double scattering_pdf(const ray& r_in, const hitRecord& rec, const ray& scattered) const override;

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
        double refraction_index;

        static double reflectance(double cosine, double refraction_index);
};

class diffuse_light : public material {
    public:
        diffuse_light(std::shared_ptr<texture> tex) : tex(tex) {}
        diffuse_light(const color& emit) : tex(std::make_shared<solid_color>(emit)) {}

        bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const override;
        color emitted(double u, double v, const point3& p) const override;

    private:
        std::shared_ptr<texture> tex;
};

class microfacet : public material {
    public:
        microfacet(const color& base, double roughness, double metallic)
            : microfacet(std::make_shared<solid_color>(base), roughness, metallic) {}
        microfacet(std::shared_ptr<texture> base, double roughness, double metallic);

        bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const override;
        bool scatter(const ray& r_in, const hitRecord& rec, scatter_record& srec) const override;
        color brdf_cos(const ray& r_in, const hitRecord& rec, const scatter_record& srec,
                       const ray& scattered) const override;

    private:
        std::shared_ptr<texture> base;
        double alpha;
        double metallic;

        static double smith_g1(double n_dot_v, double alpha);
};

class isotropic : public material {
    public:
        isotropic(const color& albedo) : tex(std::make_shared<solid_color>(albedo)) {}
        isotropic(std::shared_ptr<texture> tex) : tex(tex) {}

        bool scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const override;
        bool scatter(const ray& r_in, const hitRecord& rec, scatter_record& srec) const override;
        double scattering_pdf(const ray& r_in, const hitRecord& rec, const ray& scattered) const override;

    private:
        std::shared_ptr<texture> tex;
};
