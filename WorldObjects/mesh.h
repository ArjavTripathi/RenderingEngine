#pragma once

#include "hittable.h"
#include "material.h"
#include "Vec3.h"

#include <memory>
#include <string>

// Loads a Wavefront .obj file (v / vt / vn / f, any polygon is fan-triangulated)
// and returns its triangles organised in a BVH. Vertices are scaled, then offset.
// Throws std::runtime_error if the file cannot be read or has no faces.
std::shared_ptr<hittable> load_obj(const std::string& filename,
                                   std::shared_ptr<material> mat,
                                   double scale = 1.0,
                                   const vec3& offset = vec3(0, 0, 0));
