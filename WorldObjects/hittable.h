#pragma once

#include "Ray.h"
#include "interval.h"

class hitRecord {
    public:
        point3 p;
        vec3 normal;
        double t;
        bool frontface;

        void set_face_normal(const ray& r, const vec3& outward_normal);
};

class hittable {
    public:
        virtual ~hittable() = default;
        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const = 0;
};

