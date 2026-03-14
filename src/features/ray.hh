#pragma once

#include "matrix.hh"
#include "tuple.hh"

class Ray
{
public:
    Ray(Tuple origin, Tuple direction);

    Tuple origin;
    Tuple direction;

    Tuple position(float t) const;
    Ray transform(const Matrix4x4 &m) const;
};
