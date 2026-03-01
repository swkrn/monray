#include "color.hh"

#include "tuple.hh"

Color::Color(float red, float green, float blue)
    : tuple{Tuple{red, green, blue, 1}} {}

Color::Color(const Tuple tuple)
    : tuple{tuple} {
    this->tuple.w = 1;
}

bool Color::operator ==(const Color &other) const
{
    return tuple == other.tuple;
}

Color Color::operator +(const Color &other) const
{
    return Color{tuple + other.tuple};
}

Color Color::operator -(const Color &other) const
{
    return Color{tuple - other.tuple};
}

Color Color::operator *(const float scale) const
{
    return Color{
        red() * scale,
        green() * scale,
        blue() * scale,
    };
}

Color Color::operator *(const Color &other) const
{
    return Color{
        red() * other.red(),
        green() * other.green(),
        blue() * other.blue(),
    };
}
