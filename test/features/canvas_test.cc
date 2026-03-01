#include <gtest/gtest.h>

#include "canvas.hh"
#include "color.hh"

TEST(CanvasTest, Create)
{
    Canvas canvas = Canvas{10, 20};

    EXPECT_EQ(canvas.get_width(), 10);
    EXPECT_EQ(canvas.get_height(), 20);

    for (int y = 0; y < 10; ++y)
    {
        for (int x = 0; x < 20; ++x)
        {
            EXPECT_EQ(canvas.pixel_at(x, y), Color(0, 0, 0));
        }
    }
}

TEST(CanvasTest, WritePixel)
{
    Canvas canvas = Canvas{10, 20};
    Color red = Color{1, 0, 0};

    canvas.write_pixel(2, 3, red);

    EXPECT_EQ(canvas.pixel_at(2, 3), red);
}

TEST(CanvasTest, PPM_PixelData)
{
    Canvas canvas = Canvas{5, 3};

    const Color c1 = Color{1.5, 0, 0};
    const Color c2 = Color{0, 0.5, 0};
    const Color c3 = Color{-0.5, 0, 1};

    canvas.write_pixel(0, 0, c1);
    canvas.write_pixel(2, 1, c2);
    canvas.write_pixel(4, 2, c3);

    std::string ppm = canvas.to_ppm();

    EXPECT_EQ(
        ppm,
R"(P3
5 3
255
255 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 128 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 255
)"
    );
}
