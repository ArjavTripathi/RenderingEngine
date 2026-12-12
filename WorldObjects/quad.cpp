#include "quad.h"

#include <cmath>

#include "utilityfunctions.h"

quad::quad(const point3& Q, const vec3& u, const vec3& v, std::shared_ptr<material> mat)
    : Q(Q), u(u), v(v), mat(mat) {
    auto n = cross(u, v);
    normal = n.normalize();
    D = dot(normal, Q);
    w = n / dot(n, n);
    area = n.length();

    bbox = aabb(aabb(Q, Q + u + v), aabb(Q + u, Q + v));
}

bool quad::hit(const ray& r, interval rayt, hitRecord& rec) const {
    auto denom = dot(normal, r.getDirection());

    if (std::fabs(denom) < 1e-8) return false;

    auto t = (D - dot(normal, r.getOrigin())) / denom;
    if (!rayt.contains(t)) return false;

    auto intersection = r.at(t);
    vec3 planar_hitpt_vector = intersection - Q;
    auto alpha = dot(w, cross(planar_hitpt_vector, v));
    auto beta = dot(w, cross(u, planar_hitpt_vector));

    if (!is_interior(alpha, beta, rec)) return false;

    rec.t = t;
    rec.p = intersection;
    rec.mat = mat.get();
    rec.set_face_normal(r, normal);

    return true;
}

bool quad::is_interior(double a, double b, hitRecord& rec) const {
    interval unit_interval(0, 1);
    if (!unit_interval.contains(a) || !unit_interval.contains(b)) return false;

    rec.u = a;
    rec.v = b;
    return true;
}

double quad::pdf_value(const point3& origin, const vec3& direction) const {
    hitRecord rec;
    if (!this->hit(ray(origin, direction), interval(0.001, infinity), rec)) return 0;

    auto distance_squared = rec.t * rec.t * direction.lengthSquared();
    auto cosine = std::fabs(dot(direction, rec.normal) / direction.length());

    return distance_squared / (cosine * area);
}

vec3 quad::random(const point3& origin) const {
    auto p = Q + (random_double() * u) + (random_double() * v);
    return p - origin;
}

std::shared_ptr<hittable_list> box(const point3& a, const point3& b, std::shared_ptr<material> mat) {
    auto sides = std::make_shared<hittable_list>();

    auto min = point3(std::fmin(a.x(), b.x()), std::fmin(a.y(), b.y()), std::fmin(a.z(), b.z()));
    auto max = point3(std::fmax(a.x(), b.x()), std::fmax(a.y(), b.y()), std::fmax(a.z(), b.z()));

    auto dx = vec3(max.x() - min.x(), 0, 0);
    auto dy = vec3(0, max.y() - min.y(), 0);
    auto dz = vec3(0, 0, max.z() - min.z());

    sides->add(std::make_shared<quad>(point3(min.x(), min.y(), max.z()),  dx,  dy, mat));
    sides->add(std::make_shared<quad>(point3(max.x(), min.y(), max.z()), -dz,  dy, mat));
    sides->add(std::make_shared<quad>(point3(max.x(), min.y(), min.z()), -dx,  dy, mat));
    sides->add(std::make_shared<quad>(point3(min.x(), min.y(), min.z()),  dz,  dy, mat));
    sides->add(std::make_shared<quad>(point3(min.x(), max.y(), max.z()),  dx, -dz, mat));
    sides->add(std::make_shared<quad>(point3(min.x(), min.y(), min.z()),  dx,  dz, mat));

    return sides;
}
