#include "material.h"

#include <cmath>

#include "hittable.h"
#include "vec3util.h"

bool lambertian::scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const {
    auto scatter_direction = rec.normal + random_unit_vector();

    if (near_zero(scatter_direction)) scatter_direction = rec.normal;

    scattered = ray(rec.p, scatter_direction, r_in.getTime());
    attenuation = tex->value(rec.u, rec.v, rec.p);
    return true;
}

bool lambertian::scatter(const ray&, const hitRecord& rec, scatter_record& srec) const {
    srec.attenuation = tex->value(rec.u, rec.v, rec.p);
    srec.pdf_ptr = std::make_shared<cosine_pdf>(rec.normal);
    srec.skip_pdf = false;
    return true;
}

double lambertian::scattering_pdf(const ray&, const hitRecord& rec, const ray& scattered) const {
    auto cos_theta = dot(rec.normal, scattered.getDirection().normalize());
    return cos_theta < 0 ? 0 : cos_theta / pi;
}

bool metal::scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const {
    vec3 reflected = reflect(r_in.getDirection(), rec.normal);
    reflected = reflected.normalize() + (random_unit_vector() * fuzz);

    scattered = ray(rec.p, reflected, r_in.getTime());
    attenuation = albedo;
    return dot(scattered.getDirection(), rec.normal) > 0;
}

bool dielectric::scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const {
    attenuation = color(1.0, 1.0, 1.0);
    double ri = rec.frontface ? (1.0 / refraction_index) : refraction_index;

    vec3 unit_direction = r_in.getDirection().normalize();
    double cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
    double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

    bool cannot_refract = ri * sin_theta > 1.0;
    vec3 direction;

    if (cannot_refract || reflectance(cos_theta, ri) > random_double())
        direction = reflect(unit_direction, rec.normal);
    else
        direction = refract(unit_direction, rec.normal, ri);

    scattered = ray(rec.p, direction, r_in.getTime());
    return true;
}

double dielectric::reflectance(double cosine, double refraction_index) {
    auto r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow(1 - cosine, 5);
}

bool diffuse_light::scatter(const ray&, const hitRecord&, color&, ray&) const {
    return false;
}

color diffuse_light::emitted(double u, double v, const point3& p) const {
    return tex->value(u, v, p);
}

microfacet::microfacet(std::shared_ptr<texture> base, double roughness, double metallic)
    : base(base), metallic(std::fmin(1.0, std::fmax(0.0, metallic))) {
    roughness = std::fmin(1.0, std::fmax(0.0, roughness));
    alpha = std::fmax(1e-3, roughness * roughness);
}

double microfacet::smith_g1(double n_dot_v, double alpha) {
    auto a2 = alpha * alpha;
    return 2 * n_dot_v / (n_dot_v + std::sqrt(a2 + (1 - a2) * n_dot_v * n_dot_v));
}

bool microfacet::scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const {
    scatter_record srec;
    scatter(r_in, rec, srec);
    scattered = ray(rec.p, srec.pdf_ptr->generate(), r_in.getTime());
    auto pdf = srec.pdf_ptr->value(scattered.getDirection());
    if (pdf <= 0) return false;
    attenuation = brdf_cos(r_in, rec, srec, scattered) / pdf;
    return true;
}

bool microfacet::scatter(const ray& r_in, const hitRecord& rec, scatter_record& srec) const {
    vec3 wo = -r_in.getDirection().normalize();

    srec.attenuation = base->value(rec.u, rec.v, rec.p);
    srec.skip_pdf = false;

    double spec_weight = metallic + (1 - metallic) * 0.5;
    auto spec = std::make_shared<ggx_pdf>(rec.normal, wo, alpha);
    auto diff = std::make_shared<cosine_pdf>(rec.normal);
    srec.pdf_ptr = std::make_shared<mixture_pdf>(spec, diff, spec_weight);
    return true;
}

color microfacet::brdf_cos(const ray& r_in, const hitRecord& rec, const scatter_record& srec,
                           const ray& scattered) const {
    vec3 n = rec.normal;
    vec3 wo = -r_in.getDirection().normalize();
    vec3 wi = scattered.getDirection().normalize();

    auto n_dot_l = dot(n, wi);
    auto n_dot_v = dot(n, wo);
    if (n_dot_l <= 0 || n_dot_v <= 0) return color(0, 0, 0);

    vec3 h = (wo + wi).normalize();
    auto n_dot_h = dot(n, h);
    auto v_dot_h = std::fmax(0.0, dot(wo, h));

    const color& base_color = srec.attenuation;
    color F0 = color(0.04, 0.04, 0.04) * (1 - metallic) + base_color * metallic;
    color F = F0 + (color(1, 1, 1) - F0) * std::pow(1 - v_dot_h, 5);

    auto D = ggx_pdf::D(n_dot_h, alpha);
    auto G = smith_g1(n_dot_l, alpha) * smith_g1(n_dot_v, alpha);

    color specular = F * (D * G / (4 * n_dot_l * n_dot_v));
    color diffuse = (color(1, 1, 1) - F) * base_color * ((1 - metallic) / pi);

    return (diffuse + specular) * n_dot_l;
}

bool isotropic::scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const {
    scattered = ray(rec.p, random_unit_vector(), r_in.getTime());
    attenuation = tex->value(rec.u, rec.v, rec.p);
    return true;
}

bool isotropic::scatter(const ray&, const hitRecord& rec, scatter_record& srec) const {
    srec.attenuation = tex->value(rec.u, rec.v, rec.p);
    srec.pdf_ptr = std::make_shared<sphere_pdf>();
    srec.skip_pdf = false;
    return true;
}

double isotropic::scattering_pdf(const ray&, const hitRecord&, const ray&) const {
    return 1 / (4 * pi);
}
