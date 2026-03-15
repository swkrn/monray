#include "camera.hh"
#include "canvas.hh"
#include "color.hh"
#include "transform.hh"
#include "tuple.hh"
#include "world.hh"
#include <gtest/gtest.h>

TEST(CameraTest, Constructor)
{
    const int hsize = 160;
    const int vsize = 120;
    const float fov = M_PI_2;

    const auto c = Camera{hsize, vsize, fov};
    ASSERT_EQ(c.hsize, 160);
    ASSERT_EQ(c.vsize, 120);
    ASSERT_FLOAT_EQ(c.fov, M_PI_2);
}

TEST(CameraTest, PixelSize_HorizonalCanvas)
{
    const auto c = Camera{200, 125, M_PI_2};
    ASSERT_FLOAT_EQ(c.pixel_size, 0.01);
}

TEST(CameraTest, PixelSize_VerticalCanvas)
{
    const auto c = Camera{125, 200, M_PI_2};
    ASSERT_FLOAT_EQ(c.pixel_size, 0.01);
}

TEST(CameraTest, ConstructingRay_CenterOfCanvas)
{
    const auto c = Camera{201, 101, M_PI_2};
    const Ray r = c.ray_for_pixel(100, 50);

    ASSERT_EQ(r.origin, Tuple::point(0, 0, 0));
    ASSERT_EQ(r.direction, Tuple::vector(0, 0, -1));
}

TEST(CameraTest, ConstructingRay_CornerOfCanvas)
{
    const auto c = Camera{201, 101, M_PI_2};
    const Ray r = c.ray_for_pixel(0, 0);

    ASSERT_EQ(r.origin, Tuple::point(0, 0, 0));
    ASSERT_EQ(r.direction, Tuple::vector(0.66519, 0.33259, -0.66851));
}

TEST(CameraTest, ConstructingRay_WhenCameraIsTransformed)
{
    auto c = Camera{201, 101, M_PI_2};
    c.transform = Transform::rotation_y(M_PI_4) * Transform::translation(0, -2, 5);
    const Ray r = c.ray_for_pixel(100, 50);

    ASSERT_EQ(r.origin, Tuple::point(0, 2, -5));
    ASSERT_EQ(r.direction, Tuple::vector(M_SQRT2 / 2, 0, -(M_SQRT2 / 2)));
}

TEST(CameraTest, RenderingWorldWithCamera)
{
    const auto w = World::create_default();
    auto c = Camera{11, 11, M_PI_2};

    const Tuple from = Tuple::point(0, 0, -5);
    const Tuple to = Tuple::point(0, 0, 0);
    const Tuple up = Tuple::vector(0, 1, 0);

    c.transform = Transform::view_transform(from, to, up);

    const Canvas image = c.render(w);

    ASSERT_EQ(
        image.pixel_at(5, 5),
        Color(0.38066, 0.47583, 0.2855)
    );
}
