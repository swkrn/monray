#pragma once

#include <vector>

#include "ray.hh"
#include "material.hh"

class Intersection;

class Object
{
public:
    Material material;
    Matrix4x4 transform;

    Object();

    virtual ~Object() = default;

    std::vector<Intersection> intersect(const Ray &ray) const;
    virtual std::vector<Intersection> local_intersect(const Ray &local_ray) const = 0;

    Tuple normal_at(const Tuple &world_point) const;

    virtual bool operator ==(const Object &other) const = 0;

private:
    virtual Tuple local_normal_at(const Tuple &local_piont) const = 0;
};
