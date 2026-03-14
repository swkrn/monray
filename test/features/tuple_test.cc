#include <gtest/gtest.h>
#include <cmath>

#include "tuple.hh"

TEST(TupleTest, Point)
{
    Tuple tuple = {4.3, -4.2, 3.1, 1.0};

    EXPECT_FLOAT_EQ(tuple.x, 4.3);
    EXPECT_FLOAT_EQ(tuple.y, -4.2);
    EXPECT_FLOAT_EQ(tuple.z, 3.1);
    EXPECT_FLOAT_EQ(tuple.w, 1.0);
    EXPECT_EQ(tuple.type(), TupleType::POINT);
}

TEST(TupleTest, Vector)
{
    Tuple tuple = {4.3, -4.2, 3.1, 0.0};

    EXPECT_FLOAT_EQ(tuple.x, 4.3);
    EXPECT_FLOAT_EQ(tuple.y, -4.2);
    EXPECT_FLOAT_EQ(tuple.z, 3.1);
    EXPECT_FLOAT_EQ(tuple.w, 0.0);
    EXPECT_EQ(tuple.type(), TupleType::VECTOR);
}

TEST(TupleTest, Factory_Point)
{
    Tuple tuple = Tuple::point(4, -4, 3);

    EXPECT_FLOAT_EQ(tuple.x, 4);
    EXPECT_FLOAT_EQ(tuple.y, -4);
    EXPECT_FLOAT_EQ(tuple.z, 3);
    EXPECT_FLOAT_EQ(tuple.w, 1);
    EXPECT_EQ(tuple.type(), TupleType::POINT);
}

TEST(TupleTest, Factory_Vector)
{
    Tuple tuple = Tuple::vector(4, -4, 3);

    EXPECT_FLOAT_EQ(tuple.x, 4);
    EXPECT_FLOAT_EQ(tuple.y, -4);
    EXPECT_FLOAT_EQ(tuple.z, 3);
    EXPECT_FLOAT_EQ(tuple.w, 0);
    EXPECT_EQ(tuple.type(), TupleType::VECTOR);
}

TEST(TupleTest, Cmp_Eq)
{
    Tuple a = {3, -2, 5, 1};

    EXPECT_TRUE(a == Tuple(3, -2, 5, 1));
}

TEST(TupleTest, Cmp_SmallDiffEq)
{
    Tuple a = {1e-6, 0, 0, 0};

    EXPECT_TRUE(a == Tuple(2e-6, 0, 0, 0));
}

TEST(TupleTest, Cmp_NotEq)
{
    Tuple a = {0, 0, 0, 0};

    EXPECT_FALSE(a == Tuple(1, 1, 1, 1));
}

TEST(TupleTest, Add)
{
    Tuple a1 = {3, -2, 5, 1};
    Tuple a2 = {-2, 3, 1, 0};

    Tuple out = a1 + a2;

    EXPECT_FLOAT_EQ(out.x, 1);
    EXPECT_FLOAT_EQ(out.y, 1);
    EXPECT_FLOAT_EQ(out.z, 6);
    EXPECT_FLOAT_EQ(out.w, 1);
}


TEST(TupleTest, Sub_2Points)
{
    Tuple p1 = Tuple::point(3, 2, 1);
    Tuple p2 = Tuple::point(5, 6, 7);

    Tuple p_out = p1 - p2;

    EXPECT_FLOAT_EQ(p_out.x, -2);
    EXPECT_FLOAT_EQ(p_out.y, -4);
    EXPECT_FLOAT_EQ(p_out.z, -6);
    EXPECT_EQ(p_out.type(), TupleType::VECTOR);
}

TEST(TupleTest, Sub_VectorFromPoint)
{
    Tuple p1 = Tuple::point(3, 2, 1);
    Tuple p2 = Tuple::vector(5, 6, 7);

    Tuple p_out = p1 - p2;

    EXPECT_FLOAT_EQ(p_out.x, -2);
    EXPECT_FLOAT_EQ(p_out.y, -4);
    EXPECT_FLOAT_EQ(p_out.z, -6);
    EXPECT_EQ(p_out.type(), TupleType::POINT);
}

TEST(TupleTest, Sub_2Vectors)
{
    Tuple v1 = Tuple::vector(3, 2, 1);
    Tuple v2 = Tuple::vector(5, 6, 7);

    Tuple v_out = v1 - v2;

    EXPECT_FLOAT_EQ(v_out.x, -2);
    EXPECT_FLOAT_EQ(v_out.y, -4);
    EXPECT_FLOAT_EQ(v_out.z, -6);
    EXPECT_EQ(v_out.type(), TupleType::VECTOR);
}

TEST(TupleTest, Sub_VectorFromZeroVector)
{
    Tuple zero = Tuple::vector(0, 0, 0);
    Tuple v = Tuple::vector(1, -2, 3);

    Tuple neg_v = zero - v;

    EXPECT_FLOAT_EQ(neg_v.x, -1);
    EXPECT_FLOAT_EQ(neg_v.y, 2);
    EXPECT_FLOAT_EQ(neg_v.z, -3);
    EXPECT_EQ(neg_v.type(), TupleType::VECTOR);
}

TEST(TupleTest, Neg_Tuple)
{
    Tuple a = {1, -2, 3, -4};
    Tuple neg_a = -a;

    EXPECT_FLOAT_EQ(neg_a.x, -1);
    EXPECT_FLOAT_EQ(neg_a.y, 2);
    EXPECT_FLOAT_EQ(neg_a.z, -3);
    EXPECT_FLOAT_EQ(neg_a.w, 4);
}

TEST(TupleTest, Mul_TupleByScalar)
{
    Tuple a = {1, -2, 3, -4};
    Tuple out = a * 3.5;

    EXPECT_FLOAT_EQ(out.x, 3.5);
    EXPECT_FLOAT_EQ(out.y, -7);
    EXPECT_FLOAT_EQ(out.z, 10.5);
    EXPECT_FLOAT_EQ(out.w, -14);
}

TEST(TupleTest, Mul_TupleByFraction)
{
    Tuple a = {1, -2, 3, -4};
    Tuple out = a * 0.5;

    EXPECT_FLOAT_EQ(out.x, 0.5);
    EXPECT_FLOAT_EQ(out.y, -1);
    EXPECT_FLOAT_EQ(out.z, 1.5);
    EXPECT_FLOAT_EQ(out.w, -2);
}

TEST(TupleTest, Div_TupleByScalar)
{
    Tuple a = {1, -2, 3, -4};
    Tuple out = a / 2;

    EXPECT_FLOAT_EQ(out.x, 0.5);
    EXPECT_FLOAT_EQ(out.y, -1);
    EXPECT_FLOAT_EQ(out.z, 1.5);
    EXPECT_FLOAT_EQ(out.w, -2);
}

TEST(TupleTest, Magnitude_Test1)
{
    Tuple a = Tuple::vector(1, 0, 0);
    float magnitude = a.magnitude();

    EXPECT_FLOAT_EQ(magnitude, 1);
}

TEST(TupleTest, Magnitude_Test2)
{
    Tuple a = Tuple::vector(0, 1, 0);
    float magnitude = a.magnitude();

    EXPECT_FLOAT_EQ(magnitude, 1);
}

TEST(TupleTest, Magnitude_Test3)
{
    Tuple a = Tuple::vector(0, 0, 1);
    float magnitude = a.magnitude();

    EXPECT_FLOAT_EQ(magnitude, 1);
}

TEST(TupleTest, Magnitude_Test4)
{
    Tuple a = Tuple::vector(1, 2, 3);
    float magnitude = a.magnitude();

    EXPECT_FLOAT_EQ(magnitude, sqrtf(14));
}

TEST(TupleTest, Magnitude_Test5)
{
    Tuple a = Tuple::vector(-1, -2, -3);
    float magnitude = a.magnitude();

    EXPECT_FLOAT_EQ(magnitude, sqrtf(14));
}

TEST(TupleTest, Normalizing_Test1)
{
    Tuple a = Tuple::vector(4, 0, 0);
    Tuple norm_a = a.normalize();

    EXPECT_EQ(norm_a, Tuple::vector(1, 0, 0));
}

TEST(TupleTest, Normalizing_Test2)
{
    Tuple a = Tuple::vector(1, 2, 3);
    Tuple norm_a = a.normalize();

    EXPECT_EQ(norm_a, Tuple::vector(0.26726, 0.53452, 0.80178));
}

TEST(TupleTest, MagnitudeOfNormalizedVector)
{
    Tuple a = Tuple::vector(1, 2, 3);
    Tuple norm_a = a.normalize();
    float mag_norm_a = norm_a.magnitude();

    EXPECT_FLOAT_EQ(mag_norm_a, 1);
}

TEST(TupleTest, Dot)
{
    Tuple a = Tuple::vector(1, 2, 3);
    Tuple b = Tuple::vector(2, 3, 4);
    float dot = a.dot(b);

    EXPECT_FLOAT_EQ(dot, 20);
}

TEST(TupleTest, Cross_Test1)
{
    Tuple a = Tuple::vector(1, 2, 3);
    Tuple b = Tuple::vector(2, 3, 4);
    Tuple a_cross_b = a.cross(b);

    EXPECT_EQ(a_cross_b, Tuple::vector(-1, 2, -1));
}

TEST(TupleTest, Cross_Test2)
{
    Tuple a = Tuple::vector(1, 2, 3);
    Tuple b = Tuple::vector(2, 3, 4);
    Tuple b_cross_a = b.cross(a);

    EXPECT_EQ(b_cross_a, Tuple::vector(1, -2, 1));
}

TEST(TupleTest, ReflectingVectorApproachingAt45Degree)
{
    const Tuple v = Tuple::vector(1, -1, 0);
    const Tuple n = Tuple::vector(0, 1, 0);
    const Tuple r = v.reflect(n);

    EXPECT_EQ(r, Tuple::vector(1, 1, 0));
}

TEST(TupleTest, ReflectingVectorOffSlantedSurface)
{
    const Tuple v = Tuple::vector(0, -1, 0);
    const Tuple n = Tuple::vector(sqrt(2)/2, sqrt(2)/2, 0);
    const Tuple r = v.reflect(n);

    EXPECT_EQ(r, Tuple::vector(1, 0, 0));
}
