#include "intersection.hh"

#include "object.hh"

Intersection::Intersection(float t, const Object &object)
    : t{t}, object{object} {}

bool Intersection::operator==(const Intersection &other) const {
    return t == other.t &&
        object.get() == other.object.get();
}
