#pragma once

#include "Vec3.h"

using Color = Vec3;
using color = Vec3;

double linear_to_gamma(double linear_component);
void write_color(std::ostream& out, const color& pixel_color);
// Writes gamma-corrected RGB bytes to out[0..2].
void write_color(unsigned char* out, const color& pixel_color);


