#include "intersection.hh"

#include "object.hh"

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
    const Tuple normalv = object.get().normal_at(point);

    const bool inside = eyev.dot(normalv) < 0;

    return Computation{
        .t = this->t,
        .object = this->object,
        .point = point,
        .eyev = eyev,
        .normalv = (inside) ? -normalv : normalv,
        .inside = inside,
    };
}
