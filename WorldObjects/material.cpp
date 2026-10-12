#include "material.h"

#include <cmath>

#include "hittable.h"
#include "vec3util.h"

bool lambertian::scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const {
    auto scatter_direction = rec.normal + random_unit_vector();

    // Catch the degenerate case where the random vector cancels the normal.
    if (near_zero(scatter_direction)) scatter_direction = rec.normal;

    scattered = ray(rec.p, scatter_direction);
    attenuation = tex->value(rec.u, rec.v, rec.p);
    return true;
}

bool metal::scatter(const ray& r_in, const hitRecord& rec, color& attenuation, ray& scattered) const {
    vec3 reflected = reflect(r_in.getDirection(), rec.normal);
    reflected = reflected.normalize() + (random_unit_vector() * fuzz);

    scattered = ray(rec.p, reflected);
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

    scattered = ray(rec.p, direction);
    return true;
}

double dielectric::reflectance(double cosine, double refraction_index) {
    // Schlick's approximation for reflectance.
    auto r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow(1 - cosine, 5);
}
