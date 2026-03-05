#include <gtest/gtest.h>

#include "ray.hh"
#include "tuple.hh"

TEST(RayTest, Create)
{
    auto origin = Tuple::point(1, 2, 3);
    auto direction = Tuple::vector(4, 5, 6);
    Ray r = Ray(origin, direction);

    ASSERT_EQ(r.origin, origin);
    ASSERT_EQ(r.direction, direction);
}

TEST(RayTest, PointFromDistance)
{
    Ray r = Ray{
        Tuple::point(2, 3, 4),
        Tuple::vector(1, 0, 0)
    };

    ASSERT_EQ(r.position(1), Tuple::point(3, 3, 4));
    ASSERT_EQ(r.position(-1), Tuple::point(1, 3, 4));
    ASSERT_EQ(r.position(2.5), Tuple::point(4.5, 3, 4));
}
