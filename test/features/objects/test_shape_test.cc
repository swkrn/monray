#include <gtest/gtest.h>

#include "material.hh"
#include "matrix.hh"
#include "test_shape.hh"
#include "transform.hh"
#include "intersection.hh"

TEST(TestShapeTest, DefaultTransformation)
{
    const auto s = TestShape{};

    EXPECT_EQ(s.transform, Matrix4x4::identity());
}

TEST(TestShapeTest, AssigningTransformation)
{
    auto s = TestShape{};
    s.transform = Transform::translation(2, 3, 4);

    EXPECT_EQ(s.transform, Transform::translation(2, 3, 4));
}

TEST(TestShapeTest, DefaultMaterial)
{
    auto s = TestShape{};

    EXPECT_EQ(s.material, Material());
}

TEST(TestShapeTest, AssigningMaterial)
{
    auto s = TestShape{};
    auto m = Material{};
    m.ambient = 1;

    s.material = m;

    EXPECT_EQ(s.material, m);
}

TEST(TestShapeTest, IntersectingScaledShapeWithRay)
{
    Ray ray = {
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    auto s = TestShape{};
    s.transform = Transform::scaling(2, 2, 2);
    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(s.saved_ray.origin, Tuple::point(0, 0, -2.5));
    EXPECT_EQ(s.saved_ray.direction, Tuple::vector(0, 0, 0.5));
}

TEST(TestShapeTest, IntersectingTranslatedShapeWithRay)
{
    Ray ray = {
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    auto s = TestShape{};
    s.transform = Transform::translation(5, 0, 0);
    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(s.saved_ray.origin, Tuple::point(-5, 0, -5));
    EXPECT_EQ(s.saved_ray.direction, Tuple::vector(0, 0, 1));
}

TEST(TestShapeTest, ComputingNormalOnTranslateShape)
{
    auto s = TestShape{};
    s.transform = Transform::translation(0, 1, 0);

    const Tuple n = s.normal_at(Tuple::point(0, 1.70711, -0.70711));

    EXPECT_EQ(n, Tuple::vector(0, 0.70711, -0.70711));
}

TEST(TestShapeTest, ComputingNormalOnTransformedShape)
{
    auto s = TestShape{};
    s.transform = Transform::scaling(1, 0.5, 1) * Transform::rotation_z(M_PI / 5);

    const Tuple n = s.normal_at(Tuple::point(0, M_SQRT2/2, -M_SQRT2/2));

    EXPECT_EQ(n, Tuple::vector(0, 0.97014, -0.24254));
}
