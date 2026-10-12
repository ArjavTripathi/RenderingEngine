#include "hittable_list.h"


void hittable_list::add(shared_ptr<hittable> object) {
    objects.push_back(object);
    bbox = aabb(bbox, object->bounding_box());
}

void hittable_list::clear() {
    objects.clear();
    bbox = aabb();
}

bool hittable_list::hit(const ray& r, interval rayt, hitRecord& rec) const {
    hitRecord temp_rec;
        bool hit_anything = false;
        auto closest_so_far = rayt.max;

        for (const auto& object : objects) {
            if (object->hit(r, interval(rayt.min, closest_so_far), temp_rec)) {
                hit_anything = true;
                closest_so_far = temp_rec.t;
                rec = temp_rec;
            }
        }

        return hit_anything;
}