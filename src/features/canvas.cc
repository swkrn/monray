#include "canvas.hh"
#include "color.hh"

#include <algorithm>
#include <cstddef>
#include <string>

Canvas::Canvas(int width, int height)
    : width{width},
        height{height},
        pixels{static_cast<std::size_t>(width * height), Color::black()} {}

void Canvas::write_pixel(int x, int y, Color color)
{
    pixels[index_at(x, y)] = color;
}

Color Canvas::pixel_at(int x, int y) const
{
    return pixels[index_at(x, y)];
}

std::string Canvas::to_ppm() const
{
    std::string ppm = "";

    // header
    ppm.append("P3\n");
    ppm.append(std::to_string(width) + " " + std::to_string(height) + "\n");
    ppm.append("255\n");

    // body
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            const Color color = pixel_at(x, y);

            // red
            const int red = std::clamp((int)round(color.red() * 255), 0, 255);
            ppm.append(std::to_string(red));
            ppm.append(" ");

            // green
            const int green = std::clamp((int)round(color.green() * 255), 0, 255);
            ppm.append(std::to_string(green));
            ppm.append(" ");

            // blue
            const int blue = std::clamp((int)round(color.blue() * 255), 0, 255);
            ppm.append(std::to_string(blue));
            if (x != width - 1)
            {
                ppm.append(" ");
            }
        }
        ppm.append("\n");
    }

    return ppm;
}
