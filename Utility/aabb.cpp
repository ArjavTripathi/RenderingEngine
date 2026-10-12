#include "aabb.h"

#include <algorithm>

static double component(const vec3& v, int axis) {
    return axis == 0 ? v.x() : (axis == 1 ? v.y() : v.z());
}

aabb::aabb(const interval& x, const interval& y, const interval& z) : x(x), y(y), z(z) {
    pad_to_minimums();
}

aabb::aabb(const point3& a, const point3& b) {
    x = (a.x() <= b.x()) ? interval(a.x(), b.x()) : interval(b.x(), a.x());
    y = (a.y() <= b.y()) ? interval(a.y(), b.y()) : interval(b.y(), a.y());
    z = (a.z() <= b.z()) ? interval(a.z(), b.z()) : interval(b.z(), a.z());
    pad_to_minimums();
}

aabb::aabb(const aabb& box0, const aabb& box1) {
    x = interval(std::min(box0.x.min, box1.x.min), std::max(box0.x.max, box1.x.max));
    y = interval(std::min(box0.y.min, box1.y.min), std::max(box0.y.max, box1.y.max));
    z = interval(std::min(box0.z.min, box1.z.min), std::max(box0.z.max, box1.z.max));
}

const interval& aabb::axis_interval(int n) const {
    if (n == 1) return y;
    if (n == 2) return z;
    return x;
}

int aabb::longest_axis() const {
    if (x.size() > y.size()) return x.size() > z.size() ? 0 : 2;
    return y.size() > z.size() ? 1 : 2;
}

bool aabb::hit(const ray& r, interval ray_t) const {
    const point3 origin = r.getOrigin();
    const vec3 dir = r.getDirection();

    for (int axis = 0; axis < 3; axis++) {
        const interval& ax = axis_interval(axis);
        const double adinv = 1.0 / component(dir, axis);
        const double orig = component(origin, axis);

        auto t0 = (ax.min - orig) * adinv;
        auto t1 = (ax.max - orig) * adinv;

        if (t0 < t1) {
            if (t0 > ray_t.min) ray_t.min = t0;
            if (t1 < ray_t.max) ray_t.max = t1;
        } else {
            if (t1 > ray_t.min) ray_t.min = t1;
            if (t0 < ray_t.max) ray_t.max = t0;
        }

        if (ray_t.max <= ray_t.min) return false;
    }
    return true;
}

void aabb::pad_to_minimums() {
    const double delta = 0.0001;
    if (x.size() < delta) { x.min -= delta / 2; x.max += delta / 2; }
    if (y.size() < delta) { y.min -= delta / 2; y.max += delta / 2; }
    if (z.size() < delta) { z.min -= delta / 2; z.max += delta / 2; }
}
