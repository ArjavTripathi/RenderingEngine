#pragma once

#include <cmath>
#include <ostream>
#include <stdexcept>

#include "utilityfunctions.h"

class Vec3 {
    private:
        double x_, y_, z_;
    public:
        Vec3() : x_(0), y_(0), z_(0) {}
        Vec3(double x, double y, double z) : x_(x), y_(y), z_(z) {}

        Vec3 operator+(const Vec3& other) const { return Vec3(x_ + other.x_, y_ + other.y_, z_ + other.z_); }
        Vec3 operator-(const Vec3& other) const { return Vec3(x_ - other.x_, y_ - other.y_, z_ - other.z_); }
        Vec3 operator-() const { return Vec3(-x_, -y_, -z_); }
        Vec3 operator*(double scalar) const { return Vec3(x_ * scalar, y_ * scalar, z_ * scalar); }
        Vec3 operator*(const Vec3& other) const { return Vec3(x_ * other.x_, y_ * other.y_, z_ * other.z_); }
        Vec3 operator/(double scalar) const { return Vec3(x_ / scalar, y_ / scalar, z_ / scalar); }

        double lengthSquared() const { return x_ * x_ + y_ * y_ + z_ * z_; }
        double length() const { return std::sqrt(lengthSquared()); }
        Vec3 normalize() const;

        double x() const { return x_; }
        double y() const { return y_; }
        double z() const { return z_; }

        friend double dot(const Vec3& a, const Vec3& b);
        friend std::ostream& operator<<(std::ostream& os, const Vec3& vec);
        friend Vec3 operator*(double scalar, const Vec3& vec);
        friend Vec3 cross(const Vec3& a, const Vec3& b);

        static Vec3 random() { return Vec3(random_double(), random_double(), random_double()); }
        static Vec3 random(double min, double max) {
            return Vec3(random_double(min, max), random_double(min, max), random_double(min, max));
        }
    };

inline Vec3 Vec3::normalize() const {
    double len = length();
    if (len == 0) {
        throw std::runtime_error("Cannot normalize a zero-length vector");
    }
    return Vec3(x_ / len, y_ / len, z_ / len);
}

inline double dot(const Vec3& a, const Vec3& b) {
    return a.x_ * b.x_ + a.y_ * b.y_ + a.z_ * b.z_;
}

inline std::ostream& operator<<(std::ostream& os, const Vec3& vec) {
    return os << "(" << vec.x_ << ", " << vec.y_ << ", " << vec.z_ << ")";
}

inline Vec3 operator*(double scalar, const Vec3& vec) {
    return Vec3(vec.x_ * scalar, vec.y_ * scalar, vec.z_ * scalar);
}

inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3(a.y_ * b.z_ - a.z_ * b.y_,
                a.z_ * b.x_ - a.x_ * b.z_,
                a.x_ * b.y_ - a.y_ * b.x_);
}

using Point3 = Vec3;
using point3 = Vec3;
using vec3 = Vec3;
