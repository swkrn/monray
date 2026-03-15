#include "sphere.hh"
#include "intersection.hh"
#include "matrix.hh"
#include "object.hh"
#include "tuple.hh"

#include <cmath>

Sphere::Sphere()
    : transform{Matrix4x4::identity()} {}

std::vector<Intersection> Sphere::intersect(const Ray &ray) const
{
    const Ray ray2 = ray.transform(transform.inverse());

    const Tuple sphere_to_ray = ray2.origin - Tuple::point(0, 0, 0);

    const float a = ray2.direction.dot(ray2.direction);
    const float b = 2 * ray2.direction.dot(sphere_to_ray);
    const float c = sphere_to_ray.dot(sphere_to_ray) - 1;

    const float discriminant = (b * b) - (4 * a * c);

    if (discriminant < 0)
    {
        return {};
    }

    const float t1 = ((-b - sqrt(discriminant)) / (2 * a));
    const float t2 = ((-b + sqrt(discriminant)) / (2 * a));

    return std::vector{
        Intersection{t1, *this},
        Intersection{t2, *this}
    };
}

Tuple Sphere::normal_at(const Tuple &world_point) const
{
    const Tuple object_point = transform.inverse() * world_point;
    const Tuple object_normal = object_point - Tuple::point(0, 0, 0);
    Tuple world_normal = transform.inverse().transpose() * object_normal;
    world_normal.w = 0;
    return world_normal.normalize();
}

bool Sphere::operator ==(const Object &other) const
{
    const Sphere *s = dynamic_cast<const Sphere*>(&other);
    if (!s) return false;

    return transform == s->transform &&
        material == s->material;
}
