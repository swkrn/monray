#include <gtest/gtest.h>

#include "matrix.hh"
#include "tuple.hh"

TEST(MatrixTest, Matrix4x4_Construct)
{
    Matrix4x4 m = {
        1,      2,      3,      4,
        5.5,    6.5,    7.5,    8.5,
        9,      10,     11,     12,
        13.5,   14.5,   15.5,   16.5,
    };

    ASSERT_FLOAT_EQ(m[0][0], 1);
    ASSERT_FLOAT_EQ(m[0][3], 4);
    ASSERT_FLOAT_EQ(m[1][0], 5.5);
    ASSERT_FLOAT_EQ(m[1][2], 7.5);
    ASSERT_FLOAT_EQ(m[2][2], 11);
    ASSERT_FLOAT_EQ(m[3][0], 13.5);
    ASSERT_FLOAT_EQ(m[3][2], 15.5);
}

TEST(MatrixTest, Matrix4x4_ConstructZero)
{
    Matrix4x4 m = {};

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            ASSERT_FLOAT_EQ(m[row][col], 0);
        }
    }
}

TEST(MatrixTest, Matrix3x3_Construct)
{
    Matrix3x3 m = {
        -3, -5,  0,
         1, -2, -7,
         0,  1,  1,
    };

    ASSERT_FLOAT_EQ(m[0][0], -3);
    ASSERT_FLOAT_EQ(m[1][1], -2);
    ASSERT_FLOAT_EQ(m[2][2], 1);
}

TEST(MatrixTest, Matrix3x3_ConstructZero)
{
    Matrix3x3 m = {};

    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 3; ++col)
        {
            ASSERT_FLOAT_EQ(m[row][col], 0);
        }
    }
}

TEST(MatrixTest, Matrix2x2_Construct)
{
    Matrix2x2 m = {
        -3, -5,
         1, -2,
    };

    ASSERT_FLOAT_EQ(m[0][0], -3);
    ASSERT_FLOAT_EQ(m[0][1], -5);
    ASSERT_FLOAT_EQ(m[1][0], 1);
    ASSERT_FLOAT_EQ(m[1][1], -2);
}

TEST(MatrixTest, Matrix2x2_ConstructZero)
{
    Matrix2x2 m = {};

    for (int row = 0; row < 2; ++row)
    {
        for (int col = 0; col < 2; ++col)
        {
            ASSERT_FLOAT_EQ(m[row][col], 0);
        }
    }
}

TEST(MatrixTest, Matrix4x4_Eq_Identical)
{
    Matrix4x4 a = {
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 8, 7, 6,
        5, 4, 3, 2,
    };

    Matrix4x4 b = {
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 8, 7, 6,
        5, 4, 3, 2,
    };

    ASSERT_TRUE(a == b);
}

TEST(MatrixTest, Matrix4x4_Eq_Different)
{
    Matrix4x4 a = {
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 8, 7, 6,
        5, 4, 3, 2,
    };

    Matrix4x4 b = {
        2, 3, 4, 5,
        6, 7, 8, 9,
        8, 7, 6, 5,
        4, 3, 2, 1,
    };

    ASSERT_FALSE(a == b);
}

TEST(MatrixTest, Matrix3x3_Eq_Identical)
{
    Matrix3x3 a = {
        1, 2, 3,
        5, 6, 7,
        9, 8, 7,
    };

    Matrix3x3 b = {
        1, 2, 3,
        5, 6, 7,
        9, 8, 7,
    };

    ASSERT_TRUE(a == b);
}

TEST(MatrixTest, Matrix3x3_Eq_Different)
{
    Matrix3x3 a = {
        1, 2, 3,
        5, 6, 7,
        9, 8, 7,
    };

    Matrix3x3 b = {
        2, 3, 4,
        6, 7, 8,
        8, 7, 6,
    };

    ASSERT_FALSE(a == b);
}

TEST(MatrixTest, Matrix2x2_Eq_Identical)
{
    Matrix2x2 a = {
        1, 2,
        5, 6,
    };

    Matrix2x2 b = {
        1, 2,
        5, 6,
    };

    ASSERT_TRUE(a == b);
}

TEST(MatrixTest, Matrix2x2_Eq_Different)
{
    Matrix2x2 a = {
        1, 2,
        5, 6,
    };

    Matrix2x2 b = {
        2, 3,
        6, 7,
    };

    ASSERT_FALSE(a == b);
}

TEST(MatrixTest, Matrix4x4_MulMatrix)
{
    Matrix4x4 a = {
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 8, 7, 6,
        5, 4, 3, 2,
    };

    Matrix4x4 b = {
        -2,  1,  2,  3,
         3,  2,  1, -1,
         4,  3,  6,  5,
         1,  2,  7,  8,
    };

    Matrix4x4 r = a * b;

    ASSERT_EQ(
        r,
        Matrix4x4(
            20,     22,     50,     48,
            44,     54,     114,    108,
            40,     58,     110,    102,
            16,     26,     46,     42
        )
    );
}

TEST(MatrixTest, Matrix4x4_MulTuple)
{
    Matrix4x4 a = {
        1, 2, 3, 4,
        2, 4, 4, 2,
        8, 6, 4, 1,
        0, 0, 0, 1,
    };

    Tuple b = {1, 2, 3, 1};

    Tuple r = a * b;

    ASSERT_EQ(
        r,
        Tuple(18, 24, 33, 1)
    );
}

TEST(MatrixTest, Matrix4x4_Factory_Identity)
{
    ASSERT_EQ(
        Matrix4x4::identity(),
        Matrix4x4(
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        )
    );
}

TEST(MatrixTest, Matrix4x4_MulMatrix_Identity)
{
    Matrix4x4 a = {
        0,  1,  2,  4,
        1,  2,  4,  8,
        2,  4,  8, 16,
        4,  8, 16, 32,
    };

    Matrix4x4 r = a * Matrix4x4::identity();

    ASSERT_EQ(a, r);
}

TEST(MatrixTest, Matrix4x4_Transpose)
{
    Matrix4x4 a = {
        0,  9,  3,  0,
        9,  8,  0,  8,
        1,  8,  5,  3,
        0,  0,  5,  8,
    };

    Matrix4x4 a_tran = a.transpose();

    ASSERT_EQ(
        a_tran,
        Matrix4x4(
            0,  9,  1,  0,
            9,  8,  8,  0,
            3,  0,  5,  5,
            0,  8,  3,  8
        )
    );
}

TEST(MatrixTest, Matrix4x4_Transpose_Identity)
{
    Matrix4x4 iden = Matrix4x4::identity();
    Matrix4x4 iden_tran = iden.transpose();

    ASSERT_EQ(iden, iden_tran);
}

TEST(MatrixTest, Matrix2x2_Det)
{
    Matrix2x2 a = {
         1,  5,
        -3,  2,
    };
    float det_a = a.det();

    ASSERT_FLOAT_EQ(det_a, 17);
}

TEST(MatrixTest, Matrix4x4_Submatrix)
{
    Matrix4x4 a = {
        -6,  1,  1,  6,
        -8,  5,  8,  6,
        -1,  0,  8,  2,
        -7,  1, -1,  1,
    };

    Matrix3x3 sub_a = a.submatrix(2, 1);

    ASSERT_EQ(
        sub_a,
        Matrix3x3(
            -6,  1,  6,
            -8,  8,  6,
            -7, -1,  1
        )
    );
}

TEST(MatrixTest, Matrix3x3_Submatrix)
{
    Matrix3x3 a = {
         1,  5,  0,
        -3,  2,  7,
         0,  6, -3
    };

    Matrix2x2 sub_a = a.submatrix(0, 2);

    ASSERT_EQ(
        sub_a,
        Matrix2x2(
            -3,  2,
             0,  6
        )
    );
}

TEST(MatrixTest, Matrix3x3_Minor)
{
    Matrix3x3 a = {
        3,  5,  0,
        2, -1, -7,
        6, -1,  5,
    };

    float minor = a.minor(1, 0);

    ASSERT_FLOAT_EQ(minor, 25);
}

TEST(MatrixTest, Matrix3x3_Cofactor)
{
    Matrix3x3 a = {
        3,  5,  0,
        2, -1, -7,
        6, -1,  5,
    };

    ASSERT_FLOAT_EQ(a.minor(0, 0), -12);
    ASSERT_FLOAT_EQ(a.cofactor(0, 0), -12);

    ASSERT_FLOAT_EQ(a.minor(1, 0), 25);
    ASSERT_FLOAT_EQ(a.cofactor(1, 0), -25);
}

TEST(MatrixTest, Matrix3x3_Det)
{
    Matrix3x3 a = {
         1,  2,  6,
        -5,  8, -4,
         2,  6,  4,
    };

    ASSERT_FLOAT_EQ(a.cofactor(0, 0), 56);
    ASSERT_FLOAT_EQ(a.cofactor(0, 1), 12);
    ASSERT_FLOAT_EQ(a.cofactor(0, 2), -46);

    ASSERT_FLOAT_EQ(a.det(), -196);
}

TEST(MatrixTest, Matrix4x4_Det)
{
    Matrix4x4 a = {
        -2, -8,  3,  5,
        -3,  1,  7,  3,
         1,  2, -9,  6,
        -6,  7,  7, -9,
    };

    ASSERT_FLOAT_EQ(a.cofactor(0, 0), 690);
    ASSERT_FLOAT_EQ(a.cofactor(0, 1), 447);
    ASSERT_FLOAT_EQ(a.cofactor(0, 2), 210);
    ASSERT_FLOAT_EQ(a.cofactor(0, 3), 51);

    ASSERT_FLOAT_EQ(a.det(), -4071);
}

TEST(MatrixTest, Matrix4x4_IsInvertible_True)
{
    Matrix4x4 a = {
        6,  4,  4,  4,
        5,  5,  7,  6,
        4,  9,  3, -7,
        9,  1,  7, -6,
    };

    ASSERT_TRUE(a.is_invertible());
}

TEST(MatrixTest, Matrix4x4_IsInvertible_False)
{
    Matrix4x4 a = {
       -4,  2, -2,  3,
        9,  6,  2,  6,
        0, -5,  1, -5,
        0,  0,  0,  0,
    };

    ASSERT_FALSE(a.is_invertible());
}

TEST(MatrixTest, Matrix4x4_Inverse)
{
    Matrix4x4 a = {
        -5,  2,  6, -8,
         1, -5,  1,  8,
         7,  7, -6, -7,
         1, -3,  7,  4,
    };

    Matrix4x4 b = a.inverse();

    ASSERT_FLOAT_EQ(a.det(), 532);

    ASSERT_FLOAT_EQ(a.cofactor(2, 3), -160);
    ASSERT_FLOAT_EQ(b[3][2], (float)-160/532);
    ASSERT_FLOAT_EQ(a.cofactor(3, 2), 105);
    ASSERT_FLOAT_EQ(b[2][3], (float)105/532);

    ASSERT_EQ(
        b,
        Matrix4x4(
             0.21805,  0.45113,  0.24060, -0.04511,
            -0.80827, -1.45677, -0.44361,  0.52068,
            -0.07895, -0.22368, -0.05263,  0.19737,
            -0.52256, -0.81391, -0.30075,  0.30639
        )
    );
}

TEST(MatrixTest, Matrix4x4_Inverse_Test2)
{
    Matrix4x4 a = {
         8, -5,  9,  2,
         7,  5,  6,  1,
        -6,  0,  9,  6,
        -3,  0, -9, -4,
    };

    ASSERT_EQ(
        a.inverse(),
        Matrix4x4(
            -0.15385, -0.15385, -0.28205, -0.53846,
            -0.07692,  0.12308,  0.02564,  0.03077,
             0.35897,  0.35897,  0.43590,  0.92308,
            -0.69231, -0.69231, -0.76923, -1.92308
        )
    );
}

TEST(MatrixTest, Matrix4x4_Inverse_Test3)
{
    Matrix4x4 a = {
         9,  3,  0,  9,
        -5, -2, -6, -3,
        -4,  9,  6,  4,
        -7,  6,  6,  2,
    };

    ASSERT_EQ(
        a.inverse(),
        Matrix4x4(
            -0.04074, -0.07778, 0.14444, -0.22222,
            -0.07778, 0.03333, 0.36667, -0.33333,
            -0.02901, -0.14630, -0.10926, 0.12963,
             0.17778, 0.06667, -0.26667, 0.33333
        )
    );
}

TEST(MatrixTest, Matrix4x4_MulProductByItsInverse)
{
    Matrix4x4 a = {
         3, -9,  7,  3,
         3, -8,  2, -9,
        -4,  4,  4,  1,
        -6,  5, -1,  1,
    };
    Matrix4x4 b = {
         8,  2,  2,  2,
         3, -1,  7,  0,
         7,  0,  5,  4,
         6, -2,  0,  5,
    };
    Matrix4x4 c = a * b;

    ASSERT_EQ(c * b.inverse(), a);
}
