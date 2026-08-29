#pragma once

#include "hittable.h"
#include "Vec3.h"

class sphere : public hittable {
    public:
        sphere() {}
        sphere(point3 cen, double r);

        virtual bool hit(const ray& r, double raytmin, double raytmax, hitRecord& rec) const override;
    private:
        point3 center;
        double radius;
};

