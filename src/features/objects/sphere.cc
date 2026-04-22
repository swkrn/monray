#include "sphere.hh"
#include "intersection.hh"
#include "matrix.hh"
#include "object.hh"
#include "tuple.hh"

#include <cmath>

Sphere::Sphere() {}

std::vector<Intersection> Sphere::local_intersect(const Ray &ray) const
{
    const Tuple sphere_to_ray = ray.origin - Tuple::point(0, 0, 0);

    const float a = ray.direction.dot(ray.direction);
    const float b = 2 * ray.direction.dot(sphere_to_ray);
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

Tuple Sphere::local_normal_at(const Tuple &local_point) const
{
    return local_point - Tuple::point(0, 0, 0);
}

bool Sphere::operator ==(const Object &other) const
{
    const Sphere *s = dynamic_cast<const Sphere*>(&other);
    if (!s) return false;

    return transform == s->transform &&
        material == s->material;
}
