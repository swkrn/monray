#pragma once

#include "matrix.hh"
#include "object.hh"
#include "intersection.hh"
#include "ray.hh"

#include <vector>

class Sphere : public Object
{
public:
    Matrix4x4 transform;

    Sphere();

    std::vector<Intersection> intersect(const Ray &ray) const override;

    bool operator==(const Object &other) const override;
};
