#pragma once

#include "hittable.h"
#include "Vec3.h"
#include "interval.h"

class triangle : public hittable {
    public:
        triangle(point3 v0, point3 v1, point3 v2);

        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
    private:
        point3 vertex0;
        point3 vertex1;
        point3 vertex2;

       
};