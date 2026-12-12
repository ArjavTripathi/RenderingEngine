#include "pdf.h"

#include <cmath>

#include "constants.h"
#include "utilityfunctions.h"
#include "vec3util.h"

double sphere_pdf::value(const vec3&) const {
    return 1 / (4 * pi);
}

vec3 sphere_pdf::generate() const {
    return random_unit_vector();
}

double cosine_pdf::value(const vec3& direction) const {
    auto cosine_theta = dot(direction.normalize(), uvw.w());
    return std::fmax(0, cosine_theta / pi);
}

vec3 cosine_pdf::generate() const {
    return uvw.transform(random_cosine_direction());
}

double hittable_pdf::value(const vec3& direction) const {
    return objects.pdf_value(origin, direction);
}

vec3 hittable_pdf::generate() const {
    return objects.random(origin);
}

double mixture_pdf::value(const vec3& direction) const {
    return w0 * p[0]->value(direction) + (1 - w0) * p[1]->value(direction);
}

vec3 mixture_pdf::generate() const {
    if (random_double() < w0)
        return p[0]->generate();
    else
        return p[1]->generate();
}

double ggx_pdf::D(double n_dot_h, double alpha) {
    if (n_dot_h <= 0) return 0;
    auto a2 = alpha * alpha;
    auto denom = n_dot_h * n_dot_h * (a2 - 1) + 1;
    return a2 / (pi * denom * denom);
}

double ggx_pdf::value(const vec3& direction) const {
    auto wi = direction.normalize();
    auto sum = wo + wi;
    if (near_zero(sum)) return 0;
    auto h = sum.normalize();

    auto n_dot_h = dot(uvw.w(), h);
    auto wo_dot_h = std::fabs(dot(wo, h));
    if (n_dot_h <= 0 || wo_dot_h < 1e-8) return 0;

    return D(n_dot_h, alpha) * n_dot_h / (4 * wo_dot_h);
}

vec3 ggx_pdf::generate() const {
    auto r1 = random_double();
    auto r2 = random_double();

    auto cos_theta = std::sqrt((1 - r1) / (1 + (alpha * alpha - 1) * r1));
    auto sin_theta = std::sqrt(std::fmax(0.0, 1 - cos_theta * cos_theta));
    auto phi = 2 * pi * r2;

    auto h = uvw.transform(vec3(sin_theta * std::cos(phi), sin_theta * std::sin(phi), cos_theta));

    return h * (2 * dot(wo, h)) - wo;
}
