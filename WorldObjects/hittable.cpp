#include "hittable.h"

void hitRecord::set_face_normal(const ray& r, const vec3& outward_normal) {
    frontface = dot(r.getDirection(), outward_normal) < 0;
    normal = frontface ? outward_normal : -outward_normal;
}
