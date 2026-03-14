#include "canvas.hh"
#include "color.hh"
#include "intersection.hh"
#include "light.hh"
#include "ray.hh"
#include "sphere.hh"
#include "tuple.hh"

#include <optional>
#include <string>
#include <fstream>


int main()
{
    const Tuple ray_origin = Tuple::point(0, 0, -5);

    const int wall_z = 10;
    const int wall_size = 7;

    const int canvas_pixels = 1000;

    const float pixel_size = (float)wall_size / canvas_pixels;

    const float half = (float)wall_size / 2;

    auto canvas = Canvas{canvas_pixels, canvas_pixels};

    auto sphere = Sphere{};
    sphere.material.color = Color{1, 0.2 ,1};

    const Tuple light_position = Tuple::point(-10, 10, -10);
    const Color light_color = Color{1, 1, 1};

    const Light light = Light{light_position, light_color};

    for (int y = 0; y < canvas_pixels; ++y)
    {
        const float world_y = half - pixel_size * y;

        for (int x = 0; x < canvas_pixels; ++x)
        {
            const float world_x = -half + pixel_size * x;
            const Tuple position = Tuple::point(world_x, world_y, wall_z);
            const Ray ray = {
                ray_origin,
                (position - ray_origin).normalize(),
            };
            const auto xs = sphere.intersect(ray);
            const std::optional<Intersection> hit = Intersection::hit(xs);
            if (hit.has_value())
            {
                auto point = ray.position(hit->t);
                auto normal = hit->object.get().normal_at(point);
                auto eye = -ray.direction;

                const auto color = hit->object.get().material
                    .lighting(light, point, eye, normal);

                canvas.write_pixel(x, y, color);
            }
        }
    }

    const std::string ppm = canvas.to_ppm();
    std::ofstream("plot.ppm") << ppm;

    return 0;
}
