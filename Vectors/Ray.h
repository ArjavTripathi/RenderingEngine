#pragma once

#include "Vec3.h"

class Ray {
    private:
        Point3 origin;
        Vec3 direction;
        double tm = 0;
    public:
        Ray();
        Ray(const Point3& origin, const Vec3& direction);
        Ray(const Point3& origin, const Vec3& direction, double time);
        Point3 getOrigin() const;
        Vec3 getDirection() const;
        double getTime() const;
        Point3 at(double t) const;
};

using ray = Ray;
