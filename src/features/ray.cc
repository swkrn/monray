#include "ray.hh"

Ray::Ray(Tuple origin, Tuple direction)
    : origin{origin}, direction{direction} {}

Tuple Ray::position(float t)
{
    return origin + direction * t;
}
