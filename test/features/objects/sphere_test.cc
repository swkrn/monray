#include <__math/roots.h>
#include <gtest/gtest.h>
#include <vector>
#include <cmath>

#include "color.hh"
#include "intersection.hh"
#include "material.hh"
#include "matrix.hh"
#include "ray.hh"
#include "sphere.hh"
#include "transform.hh"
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

TEST(SphereTest, DefaultTransformation)
{
    auto s = Sphere{};

    EXPECT_EQ(s.transform, Matrix4x4::identity());
}

TEST(SphereTest, IntersectingScaledSphereWithRay)
{
    Ray ray = {
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    auto s = Sphere{};
    s.transform = Transform::scaling(2, 2, 2);
    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 2);
    EXPECT_EQ(xs.at(0).t, 3);
    EXPECT_EQ(xs.at(1).t, 7);
}

TEST(SphereTest, IntersectingTranslatedSphereWithRay)
{
    Ray ray = {
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    auto s = Sphere{};
    s.transform = Transform::translation(5, 0, 0);
    std::vector<Intersection> xs = s.intersect(ray);

    EXPECT_EQ(xs.size(), 0);
}

TEST(SphereTest, NormalAtPointOnXAxis)
{
    const auto s = Sphere{};
    const Tuple n = s.normal_at(Tuple::point(1, 0, 0));

    EXPECT_EQ(n, Tuple::vector(1, 0, 0));
}

TEST(SphereTest, NormalAtPointOnYAxis)
{
    const auto s = Sphere{};
    const Tuple n = s.normal_at(Tuple::point(0, 1, 0));

    EXPECT_EQ(n, Tuple::vector(0, 1, 0));
}


TEST(SphereTest, NormalAtPointOnZAxis)
{
    const auto s = Sphere{};
    const Tuple n = s.normal_at(Tuple::point(0, 0, 1));

    EXPECT_EQ(n, Tuple::vector(0, 0, 1));
}

TEST(SphereTest, NormalAtPointNonaxial)
{
    const auto s = Sphere{};
    const Tuple n = s.normal_at(Tuple::point(sqrt(3)/3, sqrt(3)/3, sqrt(3)/3));

    EXPECT_EQ(n, Tuple::vector(sqrt(3)/3, sqrt(3)/3, sqrt(3)/3));
}

TEST(SphereTest, NormalIsNormalizedVector)
{
    const auto s = Sphere{};
    const Tuple n = s.normal_at(Tuple::point(sqrt(3)/3, sqrt(3)/3, sqrt(3)/3));

    EXPECT_EQ(n, n.normalize());
}

TEST(SphereTest, ComputingNormalOnTranslatedSphere)
{
    auto s = Sphere{};
    s.transform = Transform::translation(0, 1, 0);
    const Tuple n = s.normal_at(Tuple::point(0, 1.70711, -0.70711));

    EXPECT_EQ(n, Tuple::vector(0, 0.70711, -0.70711));
}

TEST(SphereTest, ComputingNormalOnTransformedSphere)
{
    auto s = Sphere{};
    const auto m = Transform::scaling(1, 0.5, 1) * Transform::rotation_z(M_PI / 5);
    s.transform = m;

    const Tuple n = s.normal_at(Tuple::point(0, sqrt(2)/2, -sqrt(2)/2));

    EXPECT_EQ(n, Tuple::vector(0, 0.97014, -0.24254));
}

TEST(SphereTest, HasDefaultMaterial)
{
    const auto s = Sphere{};
    const auto m = s.material;

    EXPECT_EQ(m, Material());
}

TEST(SphereTest, AssignedMaterial)
{
    auto s = Sphere{};

    auto m = Material{};
    m.ambient = 1;

    s.material = m;

    EXPECT_EQ(s.material, m);
}

TEST(SphereTest, Eq)
{
    const auto s1 = Sphere{};
    const auto s2 = Sphere{};

    EXPECT_EQ(s1, s2);
}

TEST(SphereTest, NotEq)
{
    const auto s1 = Sphere{};

    auto s2 = Sphere{};
    s2.material.color = Color{0.5, 0.5, 0.5};

    EXPECT_FALSE(s1 == s2);
}
