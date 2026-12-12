#pragma once

#include <cmath>

#include "Vec3.h"
#include "constants.h"
#include "utilityfunctions.h"

inline vec3 random_vec3() {
    return vec3(random_double(), random_double(), random_double());
}

inline vec3 random_vec3(double min, double max) {
    return vec3(random_double(min, max), random_double(min, max), random_double(min, max));
}

inline vec3 random_unit_vector() {
    while (true) {
        auto p = random_vec3(-1, 1);
        auto lensq = p.lengthSquared();
        if (1e-160 < lensq && lensq <= 1) return p / std::sqrt(lensq);
    }
}

inline vec3 random_cosine_direction() {
    auto r1 = random_double();
    auto r2 = random_double();

    auto phi = 2 * pi * r1;
    auto x = std::cos(phi) * std::sqrt(r2);
    auto y = std::sin(phi) * std::sqrt(r2);
    auto z = std::sqrt(1 - r2);

    return vec3(x, y, z);
}

inline vec3 random_in_unit_disk() {
    while (true) {
        auto p = vec3(random_double(-1, 1), random_double(-1, 1), 0);
        if (p.lengthSquared() < 1) return p;
    }
}

inline bool near_zero(const vec3& v) {
    const auto s = 1e-8;
    return (std::fabs(v.x()) < s) && (std::fabs(v.y()) < s) && (std::fabs(v.z()) < s);
}

inline vec3 reflect(const vec3& v, const vec3& n) {
    return v - n * (2 * dot(v, n));
}

inline vec3 refract(const vec3& uv, const vec3& n, double etai_over_etat) {
    auto cos_theta = std::fmin(dot(-uv, n), 1.0);
    vec3 r_out_perp = (uv + n * cos_theta) * etai_over_etat;
    vec3 r_out_parallel = n * (-std::sqrt(std::fabs(1.0 - r_out_perp.lengthSquared())));
    return r_out_perp + r_out_parallel;
}

inline void sphere_uv(const point3& p, double& u, double& v) {
    auto theta = std::acos(std::fmax(-1.0, std::fmin(1.0, -p.y())));
    auto phi = std::atan2(-p.z(), p.x()) + pi;

    u = phi / (2 * pi);
    v = theta / pi;
}
