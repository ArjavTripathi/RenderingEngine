#pragma once

#include "Ray.h"
#include "aabb.h"
#include "interval.h"

#include <memory>

class material;

class hitRecord {
    public:
        point3 p;
        vec3 normal;
        material* mat = nullptr;
        double t;
        double u = 0;
        double v = 0;
        bool frontface;

        void set_face_normal(const ray& r, const vec3& outward_normal);
};

class hittable {
    public:
        virtual ~hittable() = default;
        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const = 0;
        virtual aabb bounding_box() const = 0;

        virtual double pdf_value(const point3&, const vec3&) const { return 0.0; }
        virtual vec3 random(const point3&) const { return vec3(1, 0, 0); }
};
