#pragma once

enum class TupleType
{
    POINT,
    VECTOR,
    UNKNOWN,
};

class Tuple
{
public:
    float x;
    float y;
    float z;
    float w;

    Tuple(float x, float y, float z, float w);

    static Tuple point(float x, float y, float z)
    {
        return Tuple{x, y, z, 1.0};
    }
    static Tuple vector(float x, float y, float z)
    {
        return Tuple{x, y, z, 0.0};
    }

    TupleType type() const;

    bool operator ==(const Tuple &other) const;

    Tuple operator +(const Tuple &other) const;
    Tuple operator -(const Tuple &other) const;
    Tuple operator -() const;
    Tuple operator *(const float scale) const;
    Tuple operator /(const float divider) const;

    float magnitude() const;
    Tuple normalize() const;

    float dot(const Tuple &other) const;
    Tuple cross(const Tuple &other) const;

    Tuple reflect(const Tuple normal) const;
};
