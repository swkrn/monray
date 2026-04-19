#pragma once

#include <cmath>

const float EPSILON = 1e-4f;

inline bool cmp_float(float a, float b)
{
    return std::fabs(a - b) < EPSILON;
}
