#include <gtest/gtest.h>

#include "intersection.hh"
#include "plane.hh"
#include "tuple.hh"

TEST(PlaneTest, NormalOfPlaneIsConstantEverywhere)
{
    const auto p = Plane{};

    const Tuple n1 = p.normal_at(Tuple::point(0, 0, 0));
    const Tuple n2 = p.normal_at(Tuple::point(10, 0, 10));
    const Tuple n3 = p.normal_at(Tuple::point(-50, 0, -50));

    EXPECT_EQ(n1, Tuple::vector(0, 1, 0));
    EXPECT_EQ(n2, Tuple::vector(0, 1, 0));
    EXPECT_EQ(n3, Tuple::vector(0, 1, 0));
}

TEST(PlaneTest, IntersectWithRayParallelToPlane)
{
    const auto p = Plane{};
    const auto r = Ray{
        Tuple::point(0, 10, 0),
        Tuple::vector(0, 0, 1),
    };

    const std::vector<Intersection> xs = p.local_intersect(r);

    EXPECT_TRUE(xs.empty());
}

TEST(PlaneTest, IntersectWithCoplanarRay)
{
    const auto p = Plane{};
    const auto r = Ray{
        Tuple::point(0, 0, 0),
        Tuple::vector(0, 0, 1),
    };

    const std::vector<Intersection> xs = p.local_intersect(r);

    EXPECT_TRUE(xs.empty());
}

TEST(PlaneTest, RayIntersectingPlaneFromAbove)
{
    const auto p = Plane{};
    const auto r = Ray{
        Tuple::point(0, 1, 0),
        Tuple::vector(0, -1, 0),
    };

    const std::vector<Intersection> xs = p.local_intersect(r);

    EXPECT_EQ(xs.size(), 1);
    EXPECT_EQ(xs.at(0).t, 1);
    EXPECT_EQ(xs.at(0).object.get(), p);
}

TEST(PlaneTest, RayIntersectingPlaneFromBelow)
{
    const auto p = Plane{};
    const auto r = Ray{
        Tuple::point(0, -1, 0),
        Tuple::vector(0, 1, 0),
    };

    const std::vector<Intersection> xs = p.local_intersect(r);

    EXPECT_EQ(xs.size(), 1);
    EXPECT_EQ(xs.at(0).t, 1);
    EXPECT_EQ(xs.at(0).object.get(), p);
}
