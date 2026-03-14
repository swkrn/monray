#include "tuple.hh"

#include "compare.hh"

Tuple::Tuple(float x, float y, float z, float w)
    : x{x}, y{y}, z{z}, w{w} {}

TupleType Tuple::type() const
{
    if (cmp_float(w, 1.0))
    {
        return TupleType::POINT;
    }
    else if (cmp_float(w, 0.0))
    {
        return TupleType::VECTOR;
    }
    else
    {
        return TupleType::UNKNOWN;
    }
}

bool Tuple::operator ==(const Tuple &other) const
{
    return cmp_float(x, other.x) &&
        cmp_float(y, other.y) &&
        cmp_float(z, other.z) &&
        cmp_float(w, other.w);
}

Tuple Tuple::operator +(const Tuple &other) const
{
    return Tuple{
        x + other.x,
        y + other.y,
        z + other.z,
        w + other.w,
    };
}

Tuple Tuple::operator -(const Tuple &other) const
{
    return Tuple{
        x - other.x,
        y - other.y,
        z - other.z,
        w - other.w,
    };
}


Tuple Tuple::operator -() const
{
    return Tuple{
        -x,
        -y,
        -z,
        -w,
    };
}

Tuple Tuple::operator *(const float scale) const
{
    return Tuple{
        x * scale,
        y * scale,
        z * scale,
        w * scale,
    };
}

Tuple Tuple::operator /(const float divider) const
{
    return Tuple{
        x / divider,
        y / divider,
        z / divider,
        w / divider,
    };
}

float Tuple::magnitude() const
{
    return sqrtf(x*x + y*y + z*z + w*w);
}

Tuple Tuple::normalize() const
{
    const float mag = magnitude();
    return Tuple{
        x / mag,
        y / mag,
        z / mag,
        w / mag,
    };
}

float Tuple::dot(const Tuple &other) const
{
    return x * other.x +
        y * other.y +
        z * other.z +
        w * other.w;
}

Tuple Tuple::cross(const Tuple &other) const
{
    return Tuple::vector(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
    );
}

Tuple Tuple::reflect(const Tuple normal) const
{
    return (*this) - normal * 2 * this->dot(normal);
}
