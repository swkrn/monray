#include "tuple.hh"

#include <cstdio>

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
        Tuple::vector(1, 1, 0).normalize(),
    };

    const Environment env = {
        Tuple::vector(0, -0.1, 0),
        Tuple::vector(-0.01, 0, 0),
    };

    while (proj.position.y > 0)
    {
        proj = tick(proj, env);
        printf(
            "Position: (%.2f, %.2f, %.2f)\n",
            proj.position.x, proj.position.y, proj.position.z
        );
    }

    return 0;
}
