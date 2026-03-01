#include "canvas.hh"
#include "tuple.hh"

#include <string>
#include <fstream>

struct Projectile
{
    Tuple position;
    Tuple velocity;
};

struct Environment
{
    Tuple gravity;
    Tuple wind;
};

Projectile tick(Projectile proj, Environment env)
{
    Tuple pos = proj.position + proj.velocity;
    Tuple v = proj.velocity + env.gravity + env.wind;
    return Projectile{pos, v};
}

int main()
{
    Projectile proj = {
        Tuple::point(0, 1, 0),
        Tuple::vector(1, 1.8, 0).normalize() * 11.25,
    };

    const Environment env = {
        Tuple::vector(0, -0.1, 0),
        Tuple::vector(-0.01, 0, 0),
    };

    Canvas canvas{900, 550};

    while (proj.position.y > 0)
    {
        proj = tick(proj, env);

        canvas.write_pixel(
            (int)proj.position.x,
            canvas.get_height() - (int)proj.position.y,
            Color{1, 0, 0}
        );

        printf(
            "Position: (%.2f, %.2f, %.2f)\n",
            proj.position.x, proj.position.y, proj.position.z);
    }

    const std::string ppm = canvas.to_ppm();
    std::ofstream("plot.ppm") << ppm;

    return 0;
}
