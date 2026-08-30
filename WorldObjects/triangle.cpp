#include "triangle.h"

triangle::triangle(point3 v0, point3 v1, point3 v2) : vertex0(v0), vertex1(v1), vertex2(v2) {}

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
    rec.set_face_normal(r, outward_normal); 

    return true;


}