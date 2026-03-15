#include "light.hh"

Light::Light(const Tuple position, const Color intensity)
    : position{position}, intensity{intensity} {}

bool Light::operator ==(const Light &other) const
{
    return position == other.position &&
        intensity == other.intensity;
}
