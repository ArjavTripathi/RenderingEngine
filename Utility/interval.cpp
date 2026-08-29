#include "interval.h"

double interval::size() const {
    return max - min;
}

bool interval::contains(double x) const {
    return (x >= min) && (x <= max);
}

bool interval::surrounds(double x) const {
    return (x > min) && (x < max);
}

const interval interval::empty    = interval(+infinity, -infinity);
const interval interval::universe = interval(-infinity, +infinity);