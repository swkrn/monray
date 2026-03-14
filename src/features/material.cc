#include "material.hh"
#include "color.hh"
#include "compare.hh"
#include <cmath>

Material::Material()
    : color{Color{1, 1, 1}},
    ambient{0.1},
    diffuse{0.9},
    specular{0.9},
    shininess{200.0} {}

Color Material::lighting(
    const Light &light,
    const Tuple &point,
    const Tuple &eyev,
    const Tuple &normalv) const
{
    // combine the surface color with the light's color/intensity
    const Color effictive_color = this->color * light.intensity;

    // find the direction to the light source
    const Tuple lightv = (light.position - point).normalize();

    // compute the ambient contribution
    const Color ambient = effictive_color * this->ambient;

    Color diffuse = Color::black();
    Color specular = Color::black();

    // light_dot_normal represents the cosine of the angle between the
    // light vector and the normal vector. A negative number mean the
    // light is on the other side of the surface
    const float light_dot_normal = lightv.dot(normalv);
    if (light_dot_normal < 0)
    {
        diffuse = Color::black();
        specular = Color::black();
    }
    else
    {
        // compute the diffuse contribution
        diffuse = effictive_color * this->diffuse * light_dot_normal;

        // reflect_dot_eye represents the cosine of the angle between the
        // reflection vector and the eye vector. A negative number means the
        // light reflects away from the eye.

        const Tuple reflectv = (-lightv).reflect(normalv);
        const float reflect_dot_eye = reflectv.dot(eyev);

        if (reflect_dot_eye <= 0)
        {
            specular = Color::black();
        }
        else
        {
            // compute the specular contribution
            const float factor = pow(reflect_dot_eye, this->shininess);
            specular = light.intensity * this->specular * factor;
        }
    }
    // add the three contributions together to get the final shading
    return ambient + diffuse + specular;
}

bool Material::operator ==(const Material &other) const
{
    return color == other.color &&
    cmp_float(ambient, other.ambient) &&
    cmp_float(diffuse, other.diffuse) &&
    cmp_float(specular, other.specular) &&
    cmp_float(shininess, other.shininess);
}
