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

TEST(IntersectionTest, Hit_PositiveT)
{
    auto s = Sphere{};
    auto i1 = Intersection{1, s};
    auto i2 = Intersection{2, s};

    std::vector<Intersection> xs = {i1, i2};

    auto i = Intersection::hit(xs);
    ASSERT_EQ(i, i1);
}
