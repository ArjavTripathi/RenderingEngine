#include "bvh.h"

#include <algorithm>
#include <stdexcept>

bvh_node::bvh_node(std::vector<std::shared_ptr<hittable>>& objects, size_t start, size_t end) {
    if (end <= start) throw std::runtime_error("bvh_node: cannot build from zero objects");

    for (size_t i = start; i < end; i++)
        bbox = aabb(bbox, objects[i]->bounding_box());

    int axis = bbox.longest_axis();
    auto comparator = [axis](const std::shared_ptr<hittable>& a, const std::shared_ptr<hittable>& b) {
        return a->bounding_box().axis_interval(axis).min < b->bounding_box().axis_interval(axis).min;
    };

    size_t object_span = end - start;

    if (object_span == 1) {
        left = right = objects[start];
    } else if (object_span == 2) {
        left = objects[start];
        right = objects[start + 1];
    } else {
        // Median split along the longest axis.
        auto mid = start + object_span / 2;
        std::nth_element(objects.begin() + start, objects.begin() + mid, objects.begin() + end, comparator);

        left = std::make_shared<bvh_node>(objects, start, mid);
        right = std::make_shared<bvh_node>(objects, mid, end);
    }
}

bool bvh_node::hit(const ray& r, interval rayt, hitRecord& rec) const {
    if (!bbox.hit(r, rayt)) return false;

    bool hit_left = left->hit(r, rayt, rec);
    bool hit_right = right->hit(r, interval(rayt.min, hit_left ? rec.t : rayt.max), rec);

    return hit_left || hit_right;
}
