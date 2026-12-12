#pragma once

#include "Color.h"

enum class tone_mapper {
    clamp,
    reinhard,
    aces
};

double luminance(const color& c);

color tone_map(const color& c, tone_mapper tm, double white_point);

double gamma_encode(double linear, double gamma);
