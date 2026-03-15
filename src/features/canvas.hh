#pragma once

#include "color.hh"

#include <string>
#include <vector>

class Canvas
{
public:
    Canvas(int width, int height);

    inline int get_width() const
    {
        return width;
    }

    inline int get_height() const
    {
        return height;
    }

    void write_pixel(int x, int y, Color color);
    Color pixel_at(int x, int y) const;

    std::string to_ppm() const;

private:
    int width;
    int height;

    std::vector<Color> pixels;

    inline int index_at(int x, int y) const
    {
        return (y * width) + x;
    }
};
