#include <gtest/gtest.h>
#include <vector>

#include "intersection.hh"
#include "sphere.hh"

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
