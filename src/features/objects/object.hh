#pragma once

#include <vector>

#include "ray.hh"
#include "material.hh"

class Intersection;

class Object
{
public:
    Material material;

    Object();

    virtual ~Object() = default;

    virtual std::vector<Intersection> intersect(const Ray &ray) const = 0;
    virtual Tuple normal_at(const Tuple &world_point) const = 0;

    virtual bool operator ==(const Object &other) const = 0;
};
