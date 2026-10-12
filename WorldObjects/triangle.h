#pragma once

#include "hittable.h"
#include "Vec3.h"
#include "interval.h"
#include "material.h"

#include <memory>

class triangle : public hittable {
    public:
        triangle(point3 v0, point3 v1, point3 v2);
        triangle(point3 v0, point3 v1, point3 v2, std::shared_ptr<material> mat);

        // Optional per-vertex data, interpolated across the face.
        void set_uvs(double u0, double v0, double u1, double v1, double u2, double v2);
        void set_normals(const vec3& n0, const vec3& n1, const vec3& n2);

        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        virtual aabb bounding_box() const override { return bbox; }
    private:
        point3 vertex0;
        point3 vertex1;
        point3 vertex2;

        std::shared_ptr<material> mat;
        aabb bbox;

        // Default uvs: vertex0 -> (0,0), vertex1 -> (1,0), vertex2 -> (0,1)
        double us[3] = {0, 1, 0};
        double vs[3] = {0, 0, 1};

        bool has_normals = false;
        vec3 normals[3];
};