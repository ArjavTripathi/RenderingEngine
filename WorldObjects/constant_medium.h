#pragma once

#include "hittable.h"
#include "material.h"
#include "texture.h"

#include <memory>

class constant_medium : public hittable {
    public:
        constant_medium(std::shared_ptr<hittable> boundary, double density, std::shared_ptr<texture> tex);
        constant_medium(std::shared_ptr<hittable> boundary, double density, const color& albedo);

        bool hit(const ray& r, interval rayt, hitRecord& rec) const override;
        aabb bounding_box() const override { return boundary->bounding_box(); }

    private:
        std::shared_ptr<hittable> boundary;
        double neg_inv_density;
        std::shared_ptr<material> phase_function;
};
