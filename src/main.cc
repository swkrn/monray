#include "canvas.hh"
#include "matrix.hh"
#include "transform.hh"
#include "tuple.hh"

#include <cstdio>
#include <string>
#include <fstream>


int main()
{
    Canvas canvas{100, 100};

    Tuple p = Tuple::point(0, 0, 1);

    for (int i = 0; i < 12; ++i)
    {
        Tuple draw_point =
            Transform::translation(50, 0, 50) *
            Transform::scaling(30, 30, 30) *
            p;

        canvas.write_pixel(
            static_cast<int>(draw_point.x),
            static_cast<int>(draw_point.z),
            Color{0, 1, 0}
        );
        printf("draw_point: x: %.2f, y: %.2f\n", draw_point.x, draw_point.z);

        p = Transform::rotation_y(2 * M_PI / 12) * p;
    }

    const std::string ppm = canvas.to_ppm();
    std::ofstream("plot.ppm") << ppm;

    return 0;
}
