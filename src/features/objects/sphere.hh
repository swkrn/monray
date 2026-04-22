#pragma once

#include "object.hh"
#include "intersection.hh"
#include "ray.hh"

#include <vector>

class Sphere : public Object
{
public:
    Sphere();

    Tuple local_normal_at(const Tuple &local_point) const override;

    bool operator==(const Object &other) const override;

private:
    std::vector<Intersection> local_intersect(const Ray &local_ray) const override;
};
