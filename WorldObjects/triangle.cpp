#include "triangle.h"

triangle::triangle(point3 v0, point3 v1, point3 v2)
    : triangle(v0, v1, v2, std::make_shared<lambertian>(color(0.5, 0.5, 0.5))) {}

triangle::triangle(point3 v0, point3 v1, point3 v2, std::shared_ptr<material> mat)
    : vertex0(v0), vertex1(v1), vertex2(v2), mat(mat) {
    bbox = aabb(aabb(v0, v1), aabb(v1, v2));
}

void triangle::set_uvs(double u0, double v0, double u1, double v1, double u2, double v2) {
    us[0] = u0; us[1] = u1; us[2] = u2;
    vs[0] = v0; vs[1] = v1; vs[2] = v2;
}

void triangle::set_normals(const vec3& n0, const vec3& n1, const vec3& n2) {
    normals[0] = n0; normals[1] = n1; normals[2] = n2;
    has_normals = true;
}

bool triangle::hit(const ray& r, interval rayt, hitRecord& rec) const {
    auto Q = vertex0; //Using this for clarity, I used Q in my notes rather than vertex0/vertex1/vertex2
    auto n = cross(vertex1 - vertex0, vertex2 - vertex0).normalize();

    auto t = dot(n, Q - r.getOrigin()) / dot(n, r.getDirection());



    const bool isInvalidRayT = (t <= 0 || !rayt.contains(t));
    if (isInvalidRayT) return false;

    auto P = r.at(t);

    auto left = P - vertex2;
    auto e1 = vertex0 - vertex2;
    auto e2 = vertex1 - vertex2;

    auto e1_dot_e1 = dot(e1, e1);
    auto e1_dot_e2 = dot(e1, e2);
    auto e2_dot_e2 = dot(e2, e2);
    auto e1_dot_left = dot(e1, left);
    auto e2_dot_left = dot(e2, left);

    auto D = e1_dot_e1 * e2_dot_e2 - e1_dot_e2 * e1_dot_e2;

    auto u = (e1_dot_left * e2_dot_e2 - e2_dot_left * e1_dot_e2) / D;
    auto v = (e1_dot_e1 * e2_dot_left - e1_dot_left * e1_dot_e2) / D;

    const bool isOutsideTriangle = (u < 0 || v < 0 || u + v > 1);
    if (isOutsideTriangle) return false;

    auto w = 1 - u - v;

    rec.t = t;
    rec.p = P;

    vec3 outward_normal = n;
    if (has_normals) {
        // u, v, w are the barycentric weights of vertex0, vertex1, vertex2.
        outward_normal = (normals[0] * u + normals[1] * v + normals[2] * w).normalize();
    }
    rec.set_face_normal(r, outward_normal);

    rec.u = u * us[0] + v * us[1] + w * us[2];
    rec.v = u * vs[0] + v * vs[1] + w * vs[2];
    rec.mat = mat;

    return true;
}