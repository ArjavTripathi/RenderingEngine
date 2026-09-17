#include "Vec3.h"
#include "utilityfunctions.h"

#include <cmath>
#include <stdexcept>

Vec3::Vec3() : x_(0), y_(0), z_(0) {}

Vec3::Vec3(double x, double y, double z) : x_(x), y_(y), z_(z) {}

Vec3 Vec3::operator+(const Vec3& other) const {
    return Vec3(x_ + other.x_, y_ + other.y_, z_ + other.z_);
}

Vec3 Vec3::operator-(const Vec3& other) const {
    return Vec3(x_ - other.x_, y_ - other.y_, z_ - other.z_);
}

Vec3 Vec3::operator-() const {
    return Vec3(-x_, -y_, -z_);
}

Vec3 Vec3::operator*(double scalar) const {
    return Vec3(x_ * scalar, y_ * scalar, z_ * scalar);
}

Vec3 Vec3::operator*(const Vec3& other) const {
    return Vec3(x_ * other.x_, y_ * other.y_, z_ * other.z_);
}

Vec3 Vec3::operator/(double scalar) const {
    return Vec3(x_ / scalar, y_ / scalar, z_ / scalar);
}

double dot(const Vec3& a, const Vec3& b) {
    return a.x_ * b.x_ + a.y_ * b.y_ + a.z_ * b.z_;
}

std::ostream& operator<<(std::ostream& os, const Vec3& vec) {
    os << "(" << vec.x_ << ", " << vec.y_ << ", " << vec.z_ << ")";
    return os;
}

Vec3 operator*(double scalar, const Vec3& vec) {
    return Vec3(vec.x_ * scalar, vec.y_ * scalar, vec.z_ * scalar);
}

double Vec3::length() const {
    return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
}

double Vec3::lengthSquared() const {
    return x_ * x_ + y_ * y_ + z_ * z_;
}

Vec3 Vec3::normalize() const {
    double len = length();
    if (len == 0) {
        throw std::runtime_error("Cannot normalize a zero-length vector");
    }
    return Vec3(x_ / len, y_ / len, z_ / len);
}

Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.y() * b.z() - a.z() * b.y(),
        a.z() * b.x() - a.x() * b.z(),
        a.x() * b.y() - a.y() * b.x()
    );
}

double Vec3::x() const { return x_; }
double Vec3::y() const { return y_; }
double Vec3::z() const { return z_; }


Vec3 Vec3::random() {
    return vec3(random_double(), random_double(), random_double());
}

Vec3 Vec3::random(double min, double max) {
    return vec3(random_double(min,max), random_double(min,max), random_double(min,max));
}
