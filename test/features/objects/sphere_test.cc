#include <gtest/gtest.h>
#include <vector>

#include "intersection.hh"
#include "ray.hh"
#include "sphere.hh"
#include "tuple.hh"

TEST(SphereTest, RayIntersects_2Points)
{
    Ray ray = {
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };
    Sphere s = {};

    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 2);
    EXPECT_EQ(xs.at(0).t, 4.0);
    EXPECT_EQ(xs.at(1).t, 6.0);
}

TEST(SphereTest, RayIntersects_Tangent)
{
    Ray ray = {
        Tuple::point(0, 1, -5),
        Tuple::vector(0, 0, 1),
    };
    Sphere s = {};

    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 2);
    EXPECT_EQ(xs.at(0).t, 5.0);
    EXPECT_EQ(xs.at(1).t, 5.0);
}

TEST(SphereTest, RayIntersects_Miss)
{
    Ray ray = {
        Tuple::point(0, 2, -5),
        Tuple::vector(0, 0, 1),
    };
    Sphere s = {};

    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 0);
}

TEST(SphereTest, RayIntersects_OriginateInsideSphere)
{
    Ray ray = {
        Tuple::point(0, 0, 0),
        Tuple::vector(0, 0, 1),
    };
    Sphere s = {};

    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 2);
    EXPECT_EQ(xs.at(0).t, -1.0);
    EXPECT_EQ(xs.at(1).t, 1.0);
}

TEST(SphereTest, RayIntersects_SphereIsBehindRay)
{
    Ray ray = {
        Tuple::point(0, 0, 5),
        Tuple::vector(0, 0, 1),
    };
    Sphere s = {};

    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 2);
    EXPECT_EQ(xs.at(0).t, -6.0);
    EXPECT_EQ(xs.at(1).t, -4.0);
}

TEST(SphereTest, IntersectSetsObjectOnIntersection)
{
    Ray ray = {
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };
    Sphere s = {};

    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 2);
    EXPECT_EQ(xs.at(0).object.get(), s);
    EXPECT_EQ(xs.at(1).object.get(), s);
}
