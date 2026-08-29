#pragma once

#include "hittable.h"
#include "Vec3.h"
#include "interval.h"

class sphere : public hittable {
    public:
        sphere() {}
        sphere(point3 cen, double r);

        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
    private:
        point3 center;
        double radius;
};

