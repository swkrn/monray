#pragma once

#include "object.hh"
#include "intersection.hh"
#include "ray.hh"

#include <vector>

class Sphere : public Object
{
public:
    Sphere();

    std::vector<Intersection> intersect(const Ray &ray) const override;

    bool operator==(const Object &other) const override;
};
