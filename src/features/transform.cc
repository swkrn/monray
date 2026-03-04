#include "transform.hh"
#include "matrix.hh"

#include <cmath>

namespace Transform
{
    Matrix4x4 translation(float x, float y, float z)
    {
        return Matrix4x4{
            1, 0, 0, x,
            0, 1, 0, y,
            0, 0, 1, z,
            0, 0, 0, 1
        };
    }

    Matrix4x4 scaling(float x, float y, float z)
    {
        return Matrix4x4{
            x, 0, 0, 0,
            0, y, 0, 0,
            0, 0, z, 0,
            0, 0, 0, 1
        };
    }

    Matrix4x4 rotation_x(float rad)
    {
        return Matrix4x4{
                    1,        0,         0,         0,
                    0, cos(rad), -sin(rad),         0,
                    0, sin(rad),  cos(rad),         0,
                    0,        0,         0,         1,
        };
    }

    Matrix4x4 rotation_y(float rad)
    {
        return Matrix4x4{
             cos(rad),         0,  sin(rad),         0,
                    0,         1,         0,         0,
            -sin(rad),         0,  cos(rad),         0,
                    0,         0,         0,         1,
        };
    }

    Matrix4x4 rotation_z(float rad)
    {
        return Matrix4x4{
             cos(rad), -sin(rad),         0,         0,
             sin(rad),  cos(rad),         0,         0,
                    0,         0,         1,         0,
                    0,         0,         0,         1,
        };
    }

    Matrix4x4 shearing(
        float x_to_y, float x_to_z,
        float y_to_x, float y_to_z,
        float z_to_x, float z_to_y
    )
    {
        return Matrix4x4{
                 1, x_to_y, x_to_z,      0,
            y_to_x,      1, y_to_z,      0,
            z_to_x, z_to_y,      1,      0,
                 0,      0,      0,      1,
        };
    }
}
