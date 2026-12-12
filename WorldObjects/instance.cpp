#include "instance.h"

#include <cmath>

#include "utilityfunctions.h"

translate::translate(std::shared_ptr<hittable> object, const vec3& offset)
    : object(object), offset(offset) {
    auto b = object->bounding_box();
    bbox = aabb(interval(b.x.min + offset.x(), b.x.max + offset.x()),
                interval(b.y.min + offset.y(), b.y.max + offset.y()),
                interval(b.z.min + offset.z(), b.z.max + offset.z()));
}

bool translate::hit(const ray& r, interval rayt, hitRecord& rec) const {
    ray offset_r(r.getOrigin() - offset, r.getDirection(), r.getTime());

    if (!object->hit(offset_r, rayt, rec)) return false;

    rec.p = rec.p + offset;
    return true;
}

rotate_y::rotate_y(std::shared_ptr<hittable> object, double angle) : object(object) {
    auto radians = degrees_to_radians(angle);
    sin_theta = std::sin(radians);
    cos_theta = std::cos(radians);
    bbox = object->bounding_box();

    double min[3] = { infinity,  infinity,  infinity};
    double max[3] = {-infinity, -infinity, -infinity};

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                auto x = i * bbox.x.max + (1 - i) * bbox.x.min;
                auto y = j * bbox.y.max + (1 - j) * bbox.y.min;
                auto z = k * bbox.z.max + (1 - k) * bbox.z.min;

                auto newx =  cos_theta * x + sin_theta * z;
                auto newz = -sin_theta * x + cos_theta * z;

                double tester[3] = {newx, y, newz};
                for (int c = 0; c < 3; c++) {
                    min[c] = std::fmin(min[c], tester[c]);
                    max[c] = std::fmax(max[c], tester[c]);
                }
            }
        }
    }

    bbox = aabb(point3(min[0], min[1], min[2]), point3(max[0], max[1], max[2]));
}

bool rotate_y::hit(const ray& r, interval rayt, hitRecord& rec) const {
    auto o = r.getOrigin();
    auto d = r.getDirection();

    auto origin = point3(cos_theta * o.x() - sin_theta * o.z(),
                         o.y(),
                         sin_theta * o.x() + cos_theta * o.z());

    auto direction = vec3(cos_theta * d.x() - sin_theta * d.z(),
                          d.y(),
                          sin_theta * d.x() + cos_theta * d.z());

    ray rotated_r(origin, direction, r.getTime());

    if (!object->hit(rotated_r, rayt, rec)) return false;

    auto p = rec.p;
    rec.p = point3( cos_theta * p.x() + sin_theta * p.z(),
                    p.y(),
                   -sin_theta * p.x() + cos_theta * p.z());

    auto n = rec.normal;
    rec.normal = vec3( cos_theta * n.x() + sin_theta * n.z(),
                       n.y(),
                      -sin_theta * n.x() + cos_theta * n.z());

    return true;
}
