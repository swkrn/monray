#include "canvas.hh"
#include "color.hh"
#include "intersection.hh"
#include "ray.hh"
#include "sphere.hh"
#include "tuple.hh"

#include <string>
#include <fstream>


int main()
{
    const Tuple ray_origin = Tuple::point(0, 0, -5);

    const int wall_z = 10;
    const int wall_size = 7;

    const int canvas_pixels = 100;

    const float pixel_size = (float)wall_size / canvas_pixels;

    const float half = (float)wall_size / 2;

    auto canvas = Canvas{canvas_pixels, canvas_pixels};
    auto color = Color{0, 1, 0};
    auto shape = Sphere{};

    for (int y = 0; y < canvas_pixels; ++y)
    {
        const float world_y = half - pixel_size * y;

        for (int x = 0; x < canvas_pixels; ++x)
        {
            const float world_x = -half + pixel_size * x;
            const Tuple position = Tuple::point(world_x, world_y, wall_z);
            const Ray r = {
                ray_origin,
                position - ray_origin,
            };
            const auto xs = shape.intersect(r);

            if (Intersection::hit(xs).has_value())
            {
                    canvas.write_pixel(
                        static_cast<int>(x),
                        static_cast<int>(y),
                        color
                    );
            }
        }
    }

    const std::string ppm = canvas.to_ppm();
    std::ofstream("plot.ppm") << ppm;

    return 0;
}
