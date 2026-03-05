#include "sphere.hh"
#include "intersection.hh"

#include <cmath>

Sphere::Sphere() {}

std::vector<Intersection> Sphere::intersect(const Ray &ray) const
{
    Tuple sphere_to_ray = ray.origin - Tuple::point(0, 0, 0);

    float a = ray.direction.dot(ray.direction);
    float b = 2 * ray.direction.dot(sphere_to_ray);
    float c = sphere_to_ray.dot(sphere_to_ray) - 1;

    float discriminant = (b * b) - (4 * a * c);

    if (discriminant < 0)
    {
        return {};
    }

    float t1 = ((-b - sqrt(discriminant)) / (2 * a));
    float t2 = ((-b + sqrt(discriminant)) / (2 * a));

    return std::vector{
        Intersection{t1, *this},
        Intersection{t2, *this}
    };
}

bool Sphere::operator ==(const Object &other) const
{
    const Sphere *s = dynamic_cast<const Sphere*>(&other);
    if (!s) return false;

    // TODO: add equal check
    return true;
}
