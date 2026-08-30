#pragma once

#include "constants.h"

class interval {
    public:
        double min, max;

        interval() : min(+infinity), max(-infinity) {}
        interval(double a, double b) : min(a), max(b) {}

        double size() const;
        bool contains(double x) const;
        bool surrounds(double x) const;
        double clamp(double x) const;

        static const interval empty, universe;
};

