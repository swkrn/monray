#include "test_shape.hh"
#include "intersection.hh"
#include "ray.hh"
#include "tuple.hh"

#include <vector>

TestShape::TestShape()
    : saved_ray{
        Ray{
            Tuple::point(0, 0, 0),
            Tuple::vector(0, 0, 1)
        }
    } {}

std::vector<Intersection> TestShape::local_intersect(const Ray &ray) const
{
    saved_ray = ray;
    return std::vector<Intersection>{};
}

Tuple TestShape::local_normal_at(const Tuple &local_point) const
{
    return local_point - Tuple::point(0, 0, 0);
}

bool TestShape::operator ==(const Object &other) const
{
    const TestShape *s = dynamic_cast<const TestShape*>(&other);
    if (!s) return false;

    return transform == s->transform &&
        material == s->material;
}
