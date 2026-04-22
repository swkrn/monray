#include "plane.hh"
#include "compare.hh"
#include "intersection.hh"

Plane::Plane() {};

std::vector<Intersection> Plane::local_intersect(const Ray &ray) const
{
    if (abs(ray.direction.y) < EPSILON)
    {
        return std::vector<Intersection>{};
    }
    const float t = -ray.origin.y / ray.direction.y;
    return std::vector<Intersection>{
        Intersection{t, *this}
    } ;
}

Tuple Plane::local_normal_at(const Tuple &local_point) const
{
    return Tuple::vector(0, 1, 0);
}

bool Plane::operator ==(const Object &other) const
{
    const Plane *s = dynamic_cast<const Plane*>(&other);
    if (!s) return false;

    return transform == s->transform &&
        material == s->material;
}
