#include "constant_medium.h"

#include <cmath>

#include "utilityfunctions.h"

constant_medium::constant_medium(std::shared_ptr<hittable> boundary, double density, std::shared_ptr<texture> tex)
    : boundary(boundary), neg_inv_density(-1 / density), phase_function(std::make_shared<isotropic>(tex)) {}

constant_medium::constant_medium(std::shared_ptr<hittable> boundary, double density, const color& albedo)
    : boundary(boundary), neg_inv_density(-1 / density), phase_function(std::make_shared<isotropic>(albedo)) {}

bool constant_medium::hit(const ray& r, interval rayt, hitRecord& rec) const {
    hitRecord rec1, rec2;

    if (!boundary->hit(r, interval::universe, rec1)) return false;
    if (!boundary->hit(r, interval(rec1.t + 0.0001, infinity), rec2)) return false;

    if (rec1.t < rayt.min) rec1.t = rayt.min;
    if (rec2.t > rayt.max) rec2.t = rayt.max;

    if (rec1.t >= rec2.t) return false;
    if (rec1.t < 0) rec1.t = 0;

    auto ray_length = r.getDirection().length();
    auto distance_inside_boundary = (rec2.t - rec1.t) * ray_length;
    auto hit_distance = neg_inv_density * std::log(random_double());

    if (hit_distance > distance_inside_boundary) return false;

    rec.t = rec1.t + hit_distance / ray_length;
    rec.p = r.at(rec.t);

    rec.normal = vec3(1, 0, 0);
    rec.frontface = true;
    rec.mat = phase_function.get();

    return true;
}
