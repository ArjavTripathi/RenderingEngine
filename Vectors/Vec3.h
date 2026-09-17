#pragma once

#include <ostream>

class Vec3 {
    private:
        double x_, y_, z_;
    public:
        Vec3();
        Vec3(double x, double y, double z);
        Vec3 operator+(const Vec3& other) const;
        Vec3 operator-(const Vec3& other) const;
        Vec3 operator-() const;
        Vec3 operator*(double scalar) const;
        Vec3 operator*(const Vec3& other) const;
        Vec3 operator/(double scalar) const;
        double length() const;
        double lengthSquared() const;
        Vec3 normalize() const;
        double x() const;
        double y() const;
        double z() const;
        friend double dot(const Vec3& a, const Vec3& b);
        friend std::ostream& operator<<(std::ostream& os, const Vec3& vec);
        friend Vec3 operator*(double scalar, const Vec3& vec);
        friend Vec3 cross(const Vec3& a, const Vec3& b);

        static Vec3 random();
        static Vec3 random(double min, double max);
    };

using Point3 = Vec3; // 3D point
using point3 = Vec3;
using vec3 = Vec3;



