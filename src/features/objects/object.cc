#include "object.hh"
#include "intersection.hh"
#include "material.hh"
#include "ray.hh"

#include <vector>

Object::Object()
    : material{Material{}},
transform{Matrix4x4::identity()} {}

std::vector<Intersection> Object::intersect(const Ray &ray) const
{
    const Ray local_ray = ray.transform(transform.inverse());
    return local_intersect(local_ray);
}

Tuple Object::normal_at(const Tuple &world_point) const
{
    const Tuple local_point = transform.inverse() * world_point;
    const Tuple local_normal = local_normal_at(local_point);
    Tuple world_normal = transform.inverse().transpose() * local_normal;
    world_normal.w = 0;
    return world_normal.normalize();
}
