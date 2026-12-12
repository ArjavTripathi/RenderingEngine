#include "sphere.h"

#include <cmath>

#include "onb.h"
#include "vec3util.h"

sphere::sphere(point3 cen, double r)
    : sphere(cen, r, std::make_shared<lambertian>(color(0.5, 0.5, 0.5))) {}

sphere::sphere(point3 cen, double r, shared_ptr<material> mat)
    : center(cen, vec3(0, 0, 0)), radius(std::fmax(0.0, r)), mat(mat) {
    auto rvec = vec3(radius, radius, radius);
    bbox = aabb(cen - rvec, cen + rvec);
}

sphere::sphere(point3 center1, point3 center2, double r, shared_ptr<material> mat)
    : center(center1, center2 - center1), radius(std::fmax(0.0, r)), mat(mat) {
    auto rvec = vec3(radius, radius, radius);
    aabb box1(center.at(0) - rvec, center.at(0) + rvec);
    aabb box2(center.at(1) - rvec, center.at(1) + rvec);
    bbox = aabb(box1, box2);
}

bool sphere::hit(const ray& r, interval rayt, hitRecord& rec) const {
    point3 current_center = center.at(r.getTime());
    vec3 oc = current_center - r.getOrigin();
    auto a = r.getDirection().lengthSquared();
    auto h = dot(r.getDirection(), oc);
    auto c = oc.lengthSquared() - radius*radius;
    auto discriminant = h*h - a*c;

    if (discriminant < 0) {
        return false;
    }

    auto sqrtd = std::sqrt(discriminant);
    auto root = (h - sqrtd) / a;

    if (!rayt.surrounds(root)) {
        root = (h + sqrtd) / a;
        if (!rayt.surrounds(root)) {
            return false;
        }
    }
    rec.t = root;
    rec.p = r.at(rec.t);
    vec3 outward_normal = (rec.p - current_center) / radius;
    rec.set_face_normal(r, outward_normal);
    sphere_uv(outward_normal, rec.u, rec.v);
    rec.mat = mat.get();

    return true;
}

double sphere::pdf_value(const point3& origin, const vec3& direction) const {
    hitRecord rec;
    if (!this->hit(ray(origin, direction), interval(0.001, infinity), rec)) return 0;

    auto dist_squared = (center.at(0) - origin).lengthSquared();

    if (dist_squared <= radius * radius) return 1 / (4 * pi);

    auto cos_theta_max = std::sqrt(1 - radius * radius / dist_squared);
    auto solid_angle = 2 * pi * (1 - cos_theta_max);

    return 1 / solid_angle;
}

vec3 sphere::random(const point3& origin) const {
    vec3 direction = center.at(0) - origin;
    auto distance_squared = direction.lengthSquared();

    if (distance_squared <= radius * radius) return random_unit_vector();

    onb uvw(direction);
    return uvw.transform(random_to_sphere(radius, distance_squared));
}

vec3 sphere::random_to_sphere(double radius, double distance_squared) {
    auto r1 = random_double();
    auto r2 = random_double();
    auto z = 1 + r2 * (std::sqrt(1 - radius * radius / distance_squared) - 1);

    auto phi = 2 * pi * r1;
    auto x = std::cos(phi) * std::sqrt(1 - z * z);
    auto y = std::sin(phi) * std::sqrt(1 - z * z);

    return vec3(x, y, z);
}
