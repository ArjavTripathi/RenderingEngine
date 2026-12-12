#pragma once

#include "hittable.h"
#include "material.h"
#include "Vec3.h"

#include <memory>
#include <string>

std::shared_ptr<hittable> load_obj(const std::string& filename,
                                   std::shared_ptr<material> mat,
                                   double scale = 1.0,
                                   const vec3& offset = vec3(0, 0, 0));
