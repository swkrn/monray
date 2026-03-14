#include "matrix.hh"
#include "compare.hh"

#include <cstring>
#include <sys/types.h>

Matrix4x4::Matrix4x4()
{
    memset(matrix, 0, sizeof(matrix));
}

Matrix4x4::Matrix4x4(
    float m00, float m01, float m02, float m03,
    float m10, float m11, float m12, float m13,
    float m20, float m21, float m22, float m23,
    float m30, float m31, float m32, float m33
)
{
    matrix[0][0] = m00; matrix[0][1] = m01; matrix[0][2] = m02; matrix[0][3] = m03;
    matrix[1][0] = m10; matrix[1][1] = m11; matrix[1][2] = m12; matrix[1][3] = m13;
    matrix[2][0] = m20; matrix[2][1] = m21; matrix[2][2] = m22; matrix[2][3] = m23;
    matrix[3][0] = m30; matrix[3][1] = m31; matrix[3][2] = m32; matrix[3][3] = m33;
}

float *Matrix4x4::operator [](int row)
{
    return matrix[row];
}

bool Matrix4x4::operator ==(const Matrix4x4 &other) const
{
    for (int row = 0; row < N; ++row)
    {
        for (int col = 0; col < N; ++col)
        {
            if (!cmp_float(
                    matrix[row][col],
                    other.matrix[row][col]
            ))
            {
                return false;
            }
        }
    }
    return true;
}

Matrix4x4 Matrix4x4::operator *(const Matrix4x4 &other) const
{
    Matrix4x4 m = {};
    for (int row = 0; row < N; ++row)
    {
        for (int col = 0; col < N; ++col)
        {
            float res = 0;
            for (int i = 0; i < N; ++i)
            {
                res += matrix[row][i] * other.matrix[i][col];
            }
            m[row][col] = res;
        }
    }
    return m;
}

Tuple Matrix4x4::operator *(const Tuple &tuple) const
{
    Tuple out = {0, 0, 0, 0};

    out.x = matrix[0][0] * tuple.x +
            matrix[0][1] * tuple.y +
            matrix[0][2] * tuple.z +
            matrix[0][3] * tuple.w;

    out.y = matrix[1][0] * tuple.x +
            matrix[1][1] * tuple.y +
            matrix[1][2] * tuple.z +
            matrix[1][3] * tuple.w;

    out.z = matrix[2][0] * tuple.x +
            matrix[2][1] * tuple.y +
            matrix[2][2] * tuple.z +
            matrix[2][3] * tuple.w;

    out.w = matrix[3][0] * tuple.x +
            matrix[3][1] * tuple.y +
            matrix[3][2] * tuple.z +
            matrix[3][3] * tuple.w;

    return out;
}

Matrix4x4 Matrix4x4::transpose() const
{
    return Matrix4x4{
        matrix[0][0], matrix[1][0], matrix[2][0], matrix[3][0],
        matrix[0][1], matrix[1][1], matrix[2][1], matrix[3][1],
        matrix[0][2], matrix[1][2], matrix[2][2], matrix[3][2],
        matrix[0][3], matrix[1][3], matrix[2][3], matrix[3][3],
    };
}

Matrix3x3 Matrix4x4::submatrix(int row, int col) const
{
    Matrix3x3 sub_mat = {};
    int sub_r = 0;
    int sub_c = 0;

    for (int r = 0; r < N; ++r)
    {
        if (r == row)
            continue;

        for (int c = 0; c < N; ++c)
        {
            if (c == col)
                continue;

            sub_mat[sub_r][sub_c] = matrix[r][c];

            ++sub_c;
        }

        sub_c = 0;
        ++sub_r;
    }
    return sub_mat;
}

float Matrix4x4::minor(int row, int col) const
{
    return submatrix(row, col).det();
}

float Matrix4x4::cofactor(int row, int col) const
{
    return (((row + col) % 2 == 0) ? 1: -1) * minor(row, col);
}

float Matrix4x4::det() const
{
    float det = 0;
    for (int i = 0; i < N; ++i)
    {
        det += matrix[0][i] * cofactor(0, i);
    }
    return det;
}

bool Matrix4x4::is_invertible() const
{
    return det() != 0;
}

Matrix4x4 Matrix4x4::inverse() const
{
    Matrix4x4 inverse_m = {};
    const float det_ = det();

    for (int row = 0; row < N; ++row)
    {
        for (int col = 0; col < N; ++col)
        {
            // note: "col, row" accomplishes the transpose operation
            inverse_m[col][row] = cofactor(row, col) / det_;
        }
    }
    return inverse_m;
}


Matrix3x3::Matrix3x3()
{
    memset(matrix, 0, sizeof(matrix));
}

Matrix3x3::Matrix3x3(
    float m00, float m01, float m02,
    float m10, float m11, float m12,
    float m20, float m21, float m22
)
{
    matrix[0][0] = m00; matrix[0][1] = m01; matrix[0][2] = m02;
    matrix[1][0] = m10; matrix[1][1] = m11; matrix[1][2] = m12;
    matrix[2][0] = m20; matrix[2][1] = m21; matrix[2][2] = m22;
}

float *Matrix3x3::operator [](int row)
{
    return matrix[row];
}

bool Matrix3x3::operator ==(const Matrix3x3 &other) const
{
    for (int row = 0; row < N; ++row)
    {
        for (int col = 0; col < N; ++col)
        {
            if (!cmp_float(
                    matrix[row][col],
                    other.matrix[row][col]
            ))
            {
                return false;
            }
        }
    }
    return true;
}

Matrix2x2 Matrix3x3::submatrix(int row, int col)
{
    Matrix2x2 sub_mat = {};
    int sub_r = 0;
    int sub_c = 0;

    for (int r = 0; r < N; ++r)
    {
        if (r == row)
            continue;

        for (int c = 0; c < N; ++c)
        {
            if (c == col)
                continue;

            sub_mat[sub_r][sub_c] = matrix[r][c];

            ++sub_c;
        }

        sub_c = 0;
        ++sub_r;
    }
    return sub_mat;
}

float Matrix3x3::minor(int row, int col)
{
    return submatrix(row, col).det();
}

float Matrix3x3::cofactor(int row, int col)
{
    return (((row + col) % 2 == 0) ? 1: -1) * minor(row, col);
}

float Matrix3x3::det()
{
    float det = 0;
    for (int i = 0; i < N; ++i)
    {
        det += matrix[0][i] * cofactor(0, i);
    }
    return det;
}


Matrix2x2::Matrix2x2()
{
    memset(matrix, 0, sizeof(matrix));
}


Matrix2x2::Matrix2x2(
    float m00, float m01,
    float m10, float m11
)
{
    matrix[0][0] = m00; matrix[0][1] = m01;
    matrix[1][0] = m10; matrix[1][1] = m11;
}

float *Matrix2x2::operator [](int row)
{
    return matrix[row];
}

bool Matrix2x2::operator ==(const Matrix2x2 &other) const
{
    for (int row = 0; row < N; ++row)
    {
        for (int col = 0; col < N; ++col)
        {
            if (!cmp_float(
                    matrix[row][col],
                    other.matrix[row][col]
            ))
            {
                return false;
            }
        }
    }
    return true;
}

float Matrix2x2::det()
{
    return (matrix[0][0] * matrix[1][1]) -
        (matrix[1][0] * matrix[0][1]);
}
