#pragma once

#include "tuple.hh"

#include "color.hh"

class Light
{
public:
    Color intensity;
    Tuple position;

    Light(const Tuple position, const Color intensity);

    bool operator ==(const Light &other) const;
};
