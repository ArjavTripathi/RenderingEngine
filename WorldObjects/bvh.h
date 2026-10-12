#pragma once

#include "hittable.h"
#include "hittable_list.h"

#include <memory>
#include <vector>

// Bounding volume hierarchy over a set of hittables.
class bvh_node : public hittable {
    public:
        bvh_node(hittable_list& list) : bvh_node(list.objects, 0, list.objects.size()) {}
        bvh_node(std::vector<std::shared_ptr<hittable>>& objects, size_t start, size_t end);

        bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        aabb bounding_box() const override { return bbox; }

    private:
        std::shared_ptr<hittable> left;
        std::shared_ptr<hittable> right;
        aabb bbox;
};
