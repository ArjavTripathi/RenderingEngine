#pragma once

#include "Vec3.h"

using Color = Vec3;
using color = Vec3;

void write_color(std::ostream& out, const color& pixel_color);
void write_color(unsigned char* dest, const color& pixel_color);


