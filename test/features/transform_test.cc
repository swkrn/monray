#include <cmath>
#include <gtest/gtest.h>

#include "matrix.hh"
#include "transform.hh"
#include "tuple.hh"

TEST(TransformTest, MulByTranslationMatrix)
{
    Matrix4x4 transform = Transform::translation(5, -3, 2);
    Tuple p = Tuple::point(-3, 4, 5);

    ASSERT_EQ(transform * p, Tuple::point(2, 1, 7));
}

TEST(TransformTest, MulByInverseOfTranslationMatrix)
{
    Matrix4x4 transform = Transform::translation(5, -3, 2);
    Matrix4x4 inv = transform.inverse();
    Tuple p = Tuple::point(-3, 4, 5);

    ASSERT_EQ(inv * p, Tuple::point(-8, 7, 3));
}

TEST(TransformTest, TranslationDoesNotAffectVectors)
{
    Matrix4x4 transform = Transform::translation(5, -3, 2);
    Tuple v = Tuple::vector(-3, 4, 5);

    ASSERT_EQ(transform * v, v);
}

TEST(TransformTest, ScalingMatrixToPoint)
{
    Matrix4x4 transform = Transform::scaling(2, 3, 4);
    Tuple p = Tuple::point(-4, 6, 8);

    ASSERT_EQ(transform * p, Tuple::point(-8, 18, 32));
}

TEST(TransformTest, ScalingMatrixToVector)
{
    Matrix4x4 transform = Transform::scaling(2, 3, 4);
    Tuple v = Tuple::vector(-4, 6, 8);

    ASSERT_EQ(transform * v, Tuple::vector(-8, 18, 32));
}

TEST(TransformTest, MulByInverseOfScalingMatrix)
{
    Matrix4x4 transform = Transform::scaling(2, 3, 4);
    Matrix4x4 inv = transform.inverse();
    Tuple v = Tuple::vector(-4, 6, 8);

    ASSERT_EQ(inv * v, Tuple::vector(-2, 2, 2));
}

TEST(TransformTest, Reflection_ScalingByNegativeValue)
{
    Matrix4x4 transform = Transform::scaling(-1, 1, 1);
    Tuple p = Tuple::point(2, 3, 4);

    ASSERT_EQ(transform * p, Tuple::point(-2, 3, 4));
}

TEST(TransformTest, RotatingAroundXAxis)
{
    Tuple p = Tuple::point(0, 1, 0);
    Matrix4x4 half_quarter = Transform::rotation_x(M_PI / 4);
    Matrix4x4 full_quarter = Transform::rotation_x(M_PI / 2);

    ASSERT_EQ(
        half_quarter * p,
        Tuple::point(0, std::sqrt(2) / 2, std::sqrt(2) / 2)
    );
    ASSERT_EQ(
        full_quarter * p,
        Tuple::point(0, 0, 1)
    );
}

TEST(TransformTest, RotatingAroundXAxis_Inverse)
{
    Tuple p = Tuple::point(0, 1, 0);
    Matrix4x4 half_quarter = Transform::rotation_x(M_PI / 4);
    Matrix4x4 inv = half_quarter.inverse();

    ASSERT_EQ(
        inv * p,
        Tuple::point(0, std::sqrt(2) / 2, -(std::sqrt(2) / 2))
    );
}

TEST(TransformTest, RotatingAroundYAxis)
{
    Tuple p = Tuple::point(0, 0, 1);
    Matrix4x4 half_quarter = Transform::rotation_y(M_PI / 4);
    Matrix4x4 full_quarter = Transform::rotation_y(M_PI / 2);

    ASSERT_EQ(
        half_quarter * p,
        Tuple::point(std::sqrt(2) / 2, 0, std::sqrt(2) / 2)
    );
    ASSERT_EQ(
        full_quarter * p,
        Tuple::point(1, 0, 0)
    );
}

TEST(TransformTest, RotatingAroundZAxis)
{
    Tuple p = Tuple::point(0, 1, 0);
    Matrix4x4 half_quarter = Transform::rotation_z(M_PI / 4);
    Matrix4x4 full_quarter = Transform::rotation_z(M_PI / 2);

    ASSERT_EQ(
        half_quarter * p,
        Tuple::point(-(std::sqrt(2) / 2), std::sqrt(2) / 2, 0)
    );
    ASSERT_EQ(
        full_quarter * p,
        Tuple::point(-1, 0, 0)
    );
}

TEST(TransformTest, Shearing_XInProportionToY)
{
    Matrix4x4 transform = Transform::shearing(1, 0, 0, 0, 0, 0);
    Tuple p = Tuple::point(2, 3, 4);

    ASSERT_EQ(transform * p, Tuple::point(5, 3, 4));
}

TEST(TransformTest, Shearing_XInProportionToZ)
{
    Matrix4x4 transform = Transform::shearing(0, 1, 0, 0, 0, 0);
    Tuple p = Tuple::point(2, 3, 4);

    ASSERT_EQ(transform * p, Tuple::point(6, 3, 4));
}

TEST(TransformTest, Shearing_YInProportionToX)
{
    Matrix4x4 transform = Transform::shearing(0, 0, 1, 0, 0, 0);
    Tuple p = Tuple::point(2, 3, 4);

    ASSERT_EQ(transform * p, Tuple::point(2, 5, 4));
}

TEST(TransformTest, Shearing_YInProportionToZ)
{
    Matrix4x4 transform = Transform::shearing(0, 0, 0, 1, 0, 0);
    Tuple p = Tuple::point(2, 3, 4);

    ASSERT_EQ(transform * p, Tuple::point(2, 7, 4));
}

TEST(TransformTest, Shearing_ZInProportionToX)
{
    Matrix4x4 transform = Transform::shearing(0, 0, 0, 0, 1, 0);
    Tuple p = Tuple::point(2, 3, 4);

    ASSERT_EQ(transform * p, Tuple::point(2, 3, 6));
}

TEST(TransformTest, Shearing_ZInProportionToY)
{
    Matrix4x4 transform = Transform::shearing(0, 0, 0, 0, 0, 1);
    Tuple p = Tuple::point(2, 3, 4);

    ASSERT_EQ(transform * p, Tuple::point(2, 3, 7));
}

TEST(TransformTest, TransforamtionsSequence)
{
    Tuple p = Tuple::point(1, 0, 1);

    Matrix4x4 A = Transform::rotation_x(M_PI / 2);
    Matrix4x4 B = Transform::scaling(5, 5, 5);
    Matrix4x4 C = Transform::translation(10, 5, 7);

    // apply rotation first
    Tuple p2 = A * p;
    ASSERT_EQ(p2, Tuple::point(1, -1, 0));

    // then apply scaling
    Tuple p3 = B * p2;
    ASSERT_EQ(p3, Tuple::point(5, -5, 0));

    // then apply translation
    Tuple p4 = C * p3;
    ASSERT_EQ(p4, Tuple::point(15, 0, 7));
}

TEST(TransformTest, ChainedTransforamtionsMustBeAppliedInReverseOrder)
{
    Tuple p = Tuple::point(1, 0, 1);

    Matrix4x4 A = Transform::rotation_x(M_PI / 2);
    Matrix4x4 B = Transform::scaling(5, 5, 5);
    Matrix4x4 C = Transform::translation(10, 5, 7);

    Matrix4x4 T = C * B * A;

    ASSERT_EQ(T * p, Tuple::point(15, 0, 7));
}

TEST(TransformTest, ViewTransform_DefaultOrientation)
{
    const Tuple from = Tuple::point(0, 0, 0);
    const Tuple to = Tuple::point(0, 0, -1);
    const Tuple up = Tuple::vector(0, 1, 0);

    const Matrix4x4 t = Transform::view_transform(from, to, up);
    ASSERT_EQ(t, Matrix4x4::identity());
}

TEST(TransformTest, ViewTransform_ViewTransformationMovesWorld)
{
    const Tuple from = Tuple::point(0, 0, 8);
    const Tuple to = Tuple::point(0, 0, 0);
    const Tuple up = Tuple::vector(0, 1, 0);

    const Matrix4x4 t = Transform::view_transform(from, to, up);
    ASSERT_EQ(t, Transform::translation(0, 0, -8));
}

TEST(TransformTest, ViewTransform_ArbitraryViewTransformation)
{
    const Tuple from = Tuple::point(1, 3, 2);
    const Tuple to = Tuple::point(4, -2, 8);
    const Tuple up = Tuple::vector(1, 1, 0);

    const Matrix4x4 t = Transform::view_transform(from, to, up);
    ASSERT_EQ(
        t,
        Matrix4x4(
            -0.50709,  0.50709,  0.67612, -2.36643,
             0.76772,  0.60609,  0.12122, -2.82843,
            -0.35857,  0.59761, -0.71714,  0.00000,
             0.00000,  0.00000,  0.00000,  1.00000
        )
    );
}
