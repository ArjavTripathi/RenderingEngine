#pragma once

#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "Vec3.h"

#include <memory>

class quad : public hittable {
    public:
        quad(const point3& Q, const vec3& u, const vec3& v, std::shared_ptr<material> mat);

        bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        aabb bounding_box() const override { return bbox; }

        double pdf_value(const point3& origin, const vec3& direction) const override;
        vec3 random(const point3& origin) const override;

    private:
        point3 Q;
        vec3 u, v;
        vec3 w;
        std::shared_ptr<material> mat;
        aabb bbox;
        vec3 normal;
        double D;
        double area;

        bool is_interior(double a, double b, hitRecord& rec) const;
};

std::shared_ptr<hittable_list> box(const point3& a, const point3& b, std::shared_ptr<material> mat);
