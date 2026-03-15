#include "canvas.hh"
#include "color.hh"

#include <algorithm>
#include <string>

Canvas::Canvas(size_t width, size_t height)
    : width{width},
        height{height},
        pixels{width * height, Color::black()} {}

void Canvas::write_pixel(int x, int y, Color color)
{
    pixels[index_at(x, y)] = color;
}

Color Canvas::pixel_at(int x, int y)
{
    return pixels[index_at(x, y)];
}

std::string Canvas::to_ppm()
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
