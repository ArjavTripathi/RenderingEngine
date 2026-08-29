#pragma once

#include "Vec3.h"


class Ray {
    private:
        Point3 origin;
        Vec3 direction;
    public:
        Ray();
        Ray(const Point3& origin, const Vec3& direction);
        Point3 getOrigin() const;
        Vec3 getDirection() const;
        Point3 at(double t) const;
};

using ray = Ray;


