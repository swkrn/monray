#include "camera.hh"
#include "canvas.hh"
#include "matrix.hh"
#include "tuple.hh"

#include <cassert>
#include <cmath>

Camera::Camera(const int hsize, const int vsize, const float fov)
    : hsize{hsize}, vsize{vsize},
    fov{fov},
    transform{Matrix4x4::identity()}
{
    const float half_view = std::tan(fov / 2);
    const float aspect = (float)hsize / vsize;



    if (aspect >= 1)
    {
        this->half_width = half_view;
        this->half_height = half_view / aspect;
    }
    else
    {
        this->half_width = half_view * aspect;
        this->half_height = half_view;
    }

    this->pixel_size = (2 * half_width) / hsize;
}

Ray Camera::ray_for_pixel(const int px, const int py) const
{
    assert((px >= 0 && px < hsize) && (py >= 0 && py < vsize));

    // the offset from the edge of the canvas to the pixel's center
    const float xoffset = (px + 0.5) * pixel_size;
    const float yoffset = (py + 0.5) * pixel_size;

    // the untransformed coordinates of the pixel in world space.
    // (the camera looks toward -z, so +x is to the *left*)
    const float world_x = half_width - xoffset;
    const float world_y = half_height - yoffset;

    // using the camera matrix, transform the canvas point and the origin,
    // and then compute the ray's direction vector.
    // (the canvas is at z=-1)
    const Tuple pixel = transform.inverse() * Tuple::point(world_x, world_y, -1);
    const Tuple origin = transform.inverse() * Tuple::point(0, 0, 0);
    const Tuple direction = (pixel - origin).normalize();

    return Ray{origin, direction};
}

Canvas Camera::render(const World &world) const
{
    auto image = Canvas{hsize, vsize};
    for (int x = 0; x < hsize; ++x)
    {
        for (int y = 0; y < vsize; ++y)
        {
            const Ray ray = ray_for_pixel(x, y);
            const Color color = world.color_at(ray);
            image.write_pixel(x, y, color);
        }
    }
    return image;
}
