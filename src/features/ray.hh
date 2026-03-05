#pragma once

#include "tuple.hh"

class Ray
{
public:
    Ray(Tuple origin, Tuple direction);

    Tuple origin;
    Tuple direction;

    Tuple position(float t);
};
