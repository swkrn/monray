#pragma once

#include <cmath>

inline bool cmp_float(float a, float b)
{
    return std::fabs(a - b) < 1e-4f;
}
