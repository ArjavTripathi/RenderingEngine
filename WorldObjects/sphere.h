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

        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        virtual aabb bounding_box() const override { return bbox; }
    private:
        point3 center;
        double radius;
        shared_ptr<material> mat;
        aabb bbox;
};

