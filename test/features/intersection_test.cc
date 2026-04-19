#include <gtest/gtest.h>
#include <vector>

#include "compare.hh"
#include "intersection.hh"
#include "ray.hh"
#include "sphere.hh"
#include "transform.hh"
#include "tuple.hh"

TEST(IntersectionTest, Create)
{
    auto s = Sphere{};
    auto i = Intersection{3.5, s};

    ASSERT_FLOAT_EQ(i.t, 3.5);
    ASSERT_EQ(i.object.get(), s);
}

TEST(IntersectionTest, Hit_AllPositiveT)
{
    auto s = Sphere{};
    auto i1 = Intersection{1, s};
    auto i2 = Intersection{2, s};

    std::vector<Intersection> xs = {i1, i2};

    auto i = Intersection::hit(xs);
    ASSERT_EQ(i, i1);
}

TEST(IntersectionTest, Hit_SomeNegativeT)
{
    auto s = Sphere{};
    auto i1 = Intersection{-1, s};
    auto i2 = Intersection{1, s};

    std::vector<Intersection> xs = {i1, i2};

    auto i = Intersection::hit(xs);
    ASSERT_EQ(i, i2);
}

TEST(IntersectionTest, Hit_AllNegativeT)
{
    auto s = Sphere{};
    auto i1 = Intersection{-2, s};
    auto i2 = Intersection{-1, s};

    std::vector<Intersection> xs = {i1, i2};

    auto i = Intersection::hit(xs);
    ASSERT_EQ(i, std::nullopt);
}

TEST(IntersectionTest, Hit_MustLowestNonnegative)
{
    auto s = Sphere{};
    auto i1 = Intersection{5, s};
    auto i2 = Intersection{7, s};
    auto i3 = Intersection{-3, s};
    auto i4 = Intersection{2, s};

    std::vector<Intersection> xs = {i1, i2, i3, i4};

    auto i = Intersection::hit(xs);
    ASSERT_EQ(i, i4);
}


TEST(IntersectionTest, PrecomputingStateOfIntersection)
{
    const auto r = Ray{
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    const auto shape = Sphere{};
    const auto i = Intersection{4, shape};

    const auto comps = i.prepare_computation(r);

    EXPECT_EQ(comps.object.get(), i.object.get());
    EXPECT_EQ(comps.point, Tuple::point(0, 0, -1));
    EXPECT_EQ(comps.eyev, Tuple::vector(0, 0, -1));
    EXPECT_EQ(comps.normalv, Tuple::vector(0, 0, -1));
}


TEST(IntersectionTest, Hit_IntersectionOccur_Outside)
{
    const auto r = Ray{
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    const auto shape = Sphere{};
    const auto i = Intersection{4, shape};

    const auto comps = i.prepare_computation(r);

    EXPECT_EQ(comps.inside, false);
}

TEST(IntersectionTest, Hit_IntersectionOccur_inside)
{
    const auto r = Ray{
        Tuple::point(0, 0, 0),
        Tuple::vector(0, 0, 1),
    };

    const auto shape = Sphere{};
    const auto i = Intersection{1, shape};

    const auto comps = i.prepare_computation(r);

    EXPECT_EQ(comps.point, Tuple::point(0, 0, 1));
    EXPECT_EQ(comps.eyev, Tuple::vector(0, 0, -1));
    EXPECT_EQ(comps.inside, true);

    // normal would have been (0, 0, 1), but is inverted!
    EXPECT_EQ(comps.normalv, Tuple::vector(0, 0, -1));
}

TEST(IntersectionTest, Hit_HitShouldOffsetPoint)
{
    const auto r = Ray{
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    auto shape = Sphere{};
    shape.transform = Transform::translation(0, 0, 1);

    const auto i = Intersection{5, shape};
    const auto comps = i.prepare_computation(r);

    EXPECT_TRUE(comps.over_point.z < -EPSILON / 2);
    EXPECT_TRUE(comps.point.z > comps.over_point.z);
}
