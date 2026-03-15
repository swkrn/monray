#pragma once

#include "ray.hh"
#include "world.hh"
#include "canvas.hh"

class Camera
{
public:
    int hsize;
    int vsize;
    float fov;

    float pixel_size;
    Matrix4x4 transform;

    Camera(const int hsize, const int vsize, const float fov);

    Ray ray_for_pixel(const int x, const int y) const;
    Canvas render(const World &world) const;

private:
    float half_width;
    float half_height;
};
