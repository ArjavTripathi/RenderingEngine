#include "hittable_list.h"


void hittable_list::add(shared_ptr<hittable> object) {
    objects.push_back(object);
}

void hittable_list::clear() {
    objects.clear();
}

bool hittable_list::hit(const ray& r, double raytmin, double raytmax, hitRecord& rec) const {
    hitRecord temp_rec;
        bool hit_anything = false;
        auto closest_so_far = raytmax;

        for (const auto& object : objects) {
            if (object->hit(r, raytmin, closest_so_far, temp_rec)) {
                hit_anything = true;
                closest_so_far = temp_rec.t;
                rec = temp_rec;
            }
        }

        return hit_anything;
}