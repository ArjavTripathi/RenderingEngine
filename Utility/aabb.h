#pragma once

#include "Ray.h"
#include "interval.h"

class aabb {
    public:
        interval x, y, z;

        aabb() {}
        aabb(const interval& x, const interval& y, const interval& z);
        aabb(const point3& a, const point3& b);
        aabb(const aabb& box0, const aabb& box1);

        const interval& axis_interval(int n) const;
        int longest_axis() const;
        bool hit(const ray& r, interval ray_t) const;

    private:
        void pad_to_minimums();
};
