#include "ray.hh"
#include "matrix.hh"

Ray::Ray(Tuple origin, Tuple direction)
    : origin{origin}, direction{direction} {}

Tuple Ray::position(float t) const
{
    return origin + direction * t;
}

Ray Ray::transform(const Matrix4x4 &m) const
{
    return Ray{
        m * origin,
        m * direction,
    };
}
