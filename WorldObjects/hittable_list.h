#pragma once

#include "hittable.h"

#include <memory>
#include <vector>

using std::shared_ptr;

class hittable_list : public hittable {
    public:
        hittable_list() {}
        hittable_list(shared_ptr<hittable> object) { add(object); }

        void clear();
        void add(shared_ptr<hittable> object);

        virtual bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        virtual aabb bounding_box() const override { return bbox; }

        double pdf_value(const point3& origin, const vec3& direction) const override;
        vec3 random(const point3& origin) const override;

    public:
        std::vector<shared_ptr<hittable>> objects;

    private:
        aabb bbox;
};
