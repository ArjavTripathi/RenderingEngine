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
        std::shared_ptr<material> mat;
        double t;
        double u = 0; // surface (texture) coordinates
        double v = 0;
        bool frontface;

        void set_face_normal(const ray& r, const vec3& outward_normal);
};

class hittable {
    public:
        virtual ~hittable() = default;
        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const = 0;
        virtual aabb bounding_box() const = 0;
};

