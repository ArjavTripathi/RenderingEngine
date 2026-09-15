#include "sphere.h"

#include <cmath>

sphere::sphere(point3 cen, double r) : center(cen), radius(std::fmax(0.0, r)) {}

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

    return true;
}