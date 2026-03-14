#pragma once

#include "tuple.hh"

class Color
{
public:
    Color(float red, float green, float blue);
    Color(const Tuple tuple);

    inline float red() const
    {
        return tuple.x;
    };

    inline float green() const
    {
        return tuple.y;
    };

    inline float blue() const
    {
        return tuple.z;
    };

    bool operator ==(const Color &other) const;

    Color operator +(const Color &other) const;
    Color operator -(const Color &other) const;
    Color operator *(const float scale) const;
    Color operator *(const Color &other) const;

    static inline Color black()
    {
        return Color{0, 0, 0};
    }

private:
    Tuple tuple;
};
