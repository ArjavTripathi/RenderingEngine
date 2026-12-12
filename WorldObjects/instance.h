#pragma once

#include "hittable.h"

#include <memory>

class translate : public hittable {
    public:
        translate(std::shared_ptr<hittable> object, const vec3& offset);

        bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        aabb bounding_box() const override { return bbox; }

    private:
        std::shared_ptr<hittable> object;
        vec3 offset;
        aabb bbox;
};

class rotate_y : public hittable {
    public:
        rotate_y(std::shared_ptr<hittable> object, double angle);

        bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        aabb bounding_box() const override { return bbox; }

    private:
        std::shared_ptr<hittable> object;
        double sin_theta;
        double cos_theta;
        aabb bbox;
};
