#pragma once

#include "matrix.hh"

namespace Transform
{
    Matrix4x4 translation(float x, float y, float z);
    Matrix4x4 scaling(float x, float y, float z);

    Matrix4x4 rotation_x(float rad);
    Matrix4x4 rotation_y(float rad);
    Matrix4x4 rotation_z(float rad);

    Matrix4x4 shearing(
        float x_to_y, float x_to_z,
        float y_to_x, float y_to_z,
        float z_to_x, float z_to_y
    );

    Matrix4x4 view_transform(
        const Tuple &from,
        const Tuple &to,
        const Tuple &up
    );
}
