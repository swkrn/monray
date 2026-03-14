#pragma once

#include "tuple.hh"

class Matrix3x3;
class Matrix2x2;

class Matrix4x4
{
public:
    Matrix4x4();

    Matrix4x4(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23,
        float m30, float m31, float m32, float m33
    );

    static Matrix4x4 identity()
    {
        return Matrix4x4{
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        };
    }

    float *operator [](int row);

    bool operator ==(const Matrix4x4 &other) const;

    Matrix4x4 operator *(const Matrix4x4 &other) const;
    Tuple operator *(const Tuple &other) const;

    Matrix4x4 transpose() const;
    Matrix3x3 submatrix(int row, int col) const;
    float minor(int row, int col) const;
    float cofactor(int row, int col) const;
    float det() const;

    bool is_invertible() const;
    Matrix4x4 inverse() const;

private:
    static const int N = 4;
    float matrix[N][N];
};


class Matrix3x3
{
public:
    Matrix3x3();

    Matrix3x3(
        float m00, float m01, float m02,
        float m10, float m11, float m12,
        float m20, float m21, float m22
    );

    float *operator [](int row);

    bool operator ==(const Matrix3x3 &other) const;

    Matrix2x2 submatrix(int row, int col);
    float minor(int row, int col);
    float cofactor(int row, int col);
    float det();

private:
    static const int N = 3;
    float matrix[N][N];
};


class Matrix2x2
{
public:
    Matrix2x2();

    Matrix2x2(
        float m00, float m01,
        float m10, float m11
    );

    float *operator [](int row);

    bool operator ==(const Matrix2x2 &other) const;

    float det();

private:
    static const int N = 2;
    float matrix[N][N];
};
