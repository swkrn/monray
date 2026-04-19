#include "color.hh"
#include "intersection.hh"
#include "object.hh"
#include "ray.hh"
#include "sphere.hh"
#include "transform.hh"
#include "tuple.hh"
#include "world.hh"
#include "light.hh"
#include "color.hh"

#include <gtest/gtest.h>
#include <memory>
#include <vector>

TEST(WorldTest, WorldEmpty)
{
    const auto w = World{};

    EXPECT_EQ(w.objects.size(), 0);
    EXPECT_EQ(w.light_source.has_value(), false);
}

TEST(WorldTest, WorldDefault)
{
    const auto w = World::create_default();

    auto s1 = Sphere{};
    s1.material.color = Color{0.8, 1.0, 0.6};
    s1.material.diffuse = 0.7;
    s1.material.specular = 0.2;

    auto s2 = Sphere{};
    s2.transform = Transform::scaling(0.5, 0.5, 0.5);

    EXPECT_EQ(w.objects.size(), 2);
    EXPECT_EQ(*w.objects.at(0), s1);
    EXPECT_EQ(*w.objects.at(1), s2);

    EXPECT_EQ(
        *w.light_source,
        Light(
            Tuple::point(-10, 10, -10),
            Color(1, 1, 1)
        )
    );
}

TEST(WorldTest, IntersectWorldWithRay)
{
    const auto w = World::create_default();
    const auto r = Ray{
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    std::vector<Intersection> xs = w.intersect_world(r);

    EXPECT_EQ(xs.size(), 4);

    EXPECT_EQ(xs.at(0).t, 4);
    EXPECT_EQ(xs.at(1).t, 4.5);
    EXPECT_EQ(xs.at(2).t, 5.5);
    EXPECT_EQ(xs.at(3).t, 6);
}

TEST(WorldTest, ShadingIntersection)
{
    const auto w = World::create_default();
    const auto r = Ray{
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 0, 1),
    };

    Object &shape = *w.objects.at(0);

    const auto i = Intersection{4, shape};
    const Computation comps = i.prepare_computation(r);
    const Color c = w.shade_hit(comps);

    EXPECT_EQ(c, Color(0.38066, 0.47583, 0.2855));
}

TEST(WorldTest, ShadingIntersection_Inside)
{
    auto w = World::create_default();
    w.light_source = Light{
        Tuple::point(0, 0.25, 0),
        Color{1, 1, 1},
    };
    const auto r = Ray{
        Tuple::point(0, 0, 0),
        Tuple::vector(0, 0, 1),
    };

    Object &shape = *w.objects.at(1);

    const auto i = Intersection{0.5, shape};
    const Computation comps = i.prepare_computation(r);
    const Color c = w.shade_hit(comps);

    EXPECT_EQ(c, Color(0.90498, 0.90498, 0.90498));
}

TEST(WorldTest, Color_RayMisses)
{
    auto w = World::create_default();
    const auto r = Ray{
        Tuple::point(0, 0, -5),
        Tuple::vector(0, 1, 0),
    };

    const Color c = w.color_at(r);

    ASSERT_EQ(c, Color::black());
}

TEST(WorldTest, Color_IntersectionBehindRay)
{
    auto w = World::create_default();

    std::unique_ptr<Object> &outer = w.objects.at(0);
    outer->material.ambient = 1;

    std::unique_ptr<Object> &inner = w.objects.at(1);
    inner->material.ambient = 1;

    const auto r = Ray{
        Tuple::point(0, 0, 0.75),
        Tuple::vector(0, 0, -1),
    };

    const Color c = w.color_at(r);

    ASSERT_EQ(c, inner->material.color);
}

TEST(WorldTest, Shadow_NoShadow_NothingIsCollinearWithPointAndLight)
{
    const auto w = World::create_default();
    const auto p = Tuple::point(0, 10, 0);

    ASSERT_EQ(
        w.is_shadowed(p),
        false
    );
}

TEST(WorldTest, Shadow_Shadow_ObjectIsBetweenPointAndLight)
{
    const auto w = World::create_default();
    const auto p = Tuple::point(10, -10, 10);

    ASSERT_EQ(
        w.is_shadowed(p),
        true
    );
}

TEST(WorldTest, Shadow_NoShadow_ObjectIsBehindLight)
{
    const auto w = World::create_default();
    const auto p = Tuple::point(-20, 20, -20);

    ASSERT_EQ(
        w.is_shadowed(p),
        false
    );
}

TEST(WorldTest, Shadow_NoShadow_ObjectIsBehindPoint)
{
    const auto w = World::create_default();
    const auto p = Tuple::point(-2, 2, -2);

    ASSERT_EQ(
        w.is_shadowed(p),
        false
    );
}

TEST(WorldTest, ShadeHitIsGivenIntersectionInShadow)
{
    auto w = World{};
    w.light_source = Light{
        Tuple::point(0, 0, -10),
        Color{1, 1, 1}
    };

    const auto s1 = Sphere{};
    w.objects.push_back(std::make_unique<Sphere>(s1));

    auto s2 = Sphere{};
    s2.transform = Transform::translation(0, 0, 10);
    w.objects.push_back(std::make_unique<Sphere>(s2));

    const auto ray = Ray{
        Tuple::point(0, 0, 5),
        Tuple::vector(0, 0, 1)
    };

    const auto i = Intersection{4, s2};

    const auto comps = i.prepare_computation(ray);
    const auto c = w.shade_hit(comps);

    ASSERT_EQ(c, Color(0.1, 0.1, 0.1));
}
