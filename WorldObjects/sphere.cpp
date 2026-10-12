#include "sphere.h"

#include <cmath>

#include "vec3util.h"

sphere::sphere(point3 cen, double r)
    : sphere(cen, r, std::make_shared<lambertian>(color(0.5, 0.5, 0.5))) {}

sphere::sphere(point3 cen, double r, shared_ptr<material> mat)
    : center(cen), radius(std::fmax(0.0, r)), mat(mat) {
    auto rvec = vec3(radius, radius, radius);
    bbox = aabb(center - rvec, center + rvec);
}

bool sphere::hit(const ray& r, interval rayt, hitRecord& rec) const {
    vec3 oc = center - r.getOrigin();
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
    vec3 outward_normal = (rec.p - center) / radius;
    rec.set_face_normal(r, outward_normal);
    sphere_uv(outward_normal, rec.u, rec.v);
    rec.mat = mat;

    return true;
}