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

        virtual bool hit(const ray& r, double raytmin, double raytmax, hitRecord& rec) const override;

    public:
        std::vector<shared_ptr<hittable>> objects;
};