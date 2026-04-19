#pragma once

#include "color.hh"
#include "light.hh"
#include "tuple.hh"

class Material
{
public:
    Color color;
    float ambient;
    float diffuse;
    float specular;
    float shininess;

    Material();

    bool operator ==(const Material &other) const;

    Color lighting(
        const Light &light,
        const Tuple &point,
        const Tuple &eyev,
        const Tuple &normalv,
        const bool in_shadow
    ) const;
};
