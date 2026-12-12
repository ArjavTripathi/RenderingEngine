#include "hittable_list.h"
#include "utilityfunctions.h"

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

double hittable_list::pdf_value(const point3& origin, const vec3& direction) const {
    if (objects.empty()) return 0.0;

    auto weight = 1.0 / objects.size();
    auto sum = 0.0;
    for (const auto& object : objects)
        sum += weight * object->pdf_value(origin, direction);

    return sum;
}

vec3 hittable_list::random(const point3& origin) const {
    if (objects.empty()) return vec3(1, 0, 0);

    auto int_size = int(objects.size());
    return objects[random_int(0, int_size - 1)]->random(origin);
}
