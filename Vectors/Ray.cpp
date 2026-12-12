#include "Ray.h"

Ray::Ray() : origin(Point3()), direction(Vec3(1, 0, 0)) {}

Ray::Ray(const Point3& origin, const Vec3& direction) : origin(origin), direction(direction) {}

Ray::Ray(const Point3& origin, const Vec3& direction, double time)
    : origin(origin), direction(direction), tm(time) {}

double Ray::getTime() const {
    return tm;
}

Point3 Ray::at(double t) const {
    return origin + direction * t;
}

Point3 Ray::getOrigin() const {
    return origin;
}

Vec3 Ray::getDirection() const {
    return direction;
}
