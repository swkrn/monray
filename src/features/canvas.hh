#pragma once

#include "color.hh"

#include <string>
#include <vector>

class Canvas
{
public:
    Canvas(size_t width, size_t height);

    inline size_t get_width() const
    {
        return width;
    }

    inline size_t get_height() const
    {
        return height;
    }

    void write_pixel(int x, int y, Color color);
    Color pixel_at(int x, int y);

    std::string to_ppm();

private:
    size_t width;
    size_t height;

    std::vector<Color> pixels;

    inline int index_at(int x, int y)
    {
        return (y * width) + x;
    }
};
