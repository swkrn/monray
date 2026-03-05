#pragma once

#include <vector>

#include "ray.hh"

class Intersection;

class Object
{
public:
    virtual std::vector<Intersection> intersect(const Ray &ray) const = 0;

    virtual bool operator ==(const Object &other) const = 0;
};
