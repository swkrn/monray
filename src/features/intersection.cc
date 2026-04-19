#include "intersection.hh"

#include "object.hh"
#include "compare.hh"

Intersection::Intersection(float t, const Object &object)
    : t{t}, object{object} {}

bool Intersection::operator==(const Intersection &other) const {
    return t == other.t &&
        object.get() == other.object.get();
}

Computation Intersection::prepare_computation(const Ray &ray) const
{
    const Tuple point = ray.position(t);

    const Tuple eyev = -ray.direction;
    Tuple normalv = object.get().normal_at(point);

    const bool inside = normalv.dot(eyev) < 0;
    if (inside)
    {
        normalv = -normalv;
    }

    const Tuple over_point = point + normalv * EPSILON;

    return Computation{
        .t = this->t,
        .object = this->object,
        .point = point,
        .eyev = eyev,
        .normalv = normalv,
        .inside = inside,
        .over_point = over_point,
    };
}
