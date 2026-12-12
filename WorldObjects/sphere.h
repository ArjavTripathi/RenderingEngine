#pragma once

#include "hittable.h"

#include <memory>
using std::shared_ptr;
#include "Vec3.h"
#include "interval.h"
#include "material.h"

class sphere : public hittable {
    public:
        sphere() {}
        sphere(point3 cen, double r);
        sphere(point3 cen, double r, shared_ptr<material> mat);
        sphere(point3 center1, point3 center2, double r, shared_ptr<material> mat);

        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        virtual aabb bounding_box() const override { return bbox; }

        double pdf_value(const point3& origin, const vec3& direction) const override;
        vec3 random(const point3& origin) const override;
    private:
        ray center;
        static vec3 random_to_sphere(double radius, double distance_squared);
        double radius;
        shared_ptr<material> mat;
        aabb bbox;
};
