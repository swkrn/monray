#include <gtest/gtest.h>

#include "color.hh"
#include "tuple.hh"

TEST(ColorTest, Color)
{
    Color color = {1.0, 0.5, 0.2};

    EXPECT_FLOAT_EQ(color.red(), 1.0);
    EXPECT_FLOAT_EQ(color.green(), 0.5);
    EXPECT_FLOAT_EQ(color.blue(), 0.2);
}

TEST(ColorTest, Color_FromTuple)
{
    Color color = {Tuple{1.0, 0.5, 0.2, 0.0}};

    EXPECT_FLOAT_EQ(color.red(), 1.0);
    EXPECT_FLOAT_EQ(color.green(), 0.5);
    EXPECT_FLOAT_EQ(color.blue(), 0.2);
}

TEST(ColorTest, Add)
{
    Color c1 = {0.9, 0.6, 0.75};
    Color c2 = {0.7, 0.1, 0.25};

    Color c_out = c1 + c2;

    EXPECT_FLOAT_EQ(c_out.red(), 1.6);
    EXPECT_FLOAT_EQ(c_out.green(), 0.7);
    EXPECT_FLOAT_EQ(c_out.blue(), 1.0);
}

TEST(ColorTest, Sub)
{
    Color c1 = {0.9, 0.6, 0.75};
    Color c2 = {0.7, 0.1, 0.25};

    Color c_out = c1 - c2;

    EXPECT_FLOAT_EQ(c_out.red(), 0.2);
    EXPECT_FLOAT_EQ(c_out.green(), 0.5);
    EXPECT_FLOAT_EQ(c_out.blue(), 0.5);
}

TEST(ColorTest, MulScalar)
{
    Color c1 = {0.2, 0.3, 0.4};
    Color c_out = c1 * 2;

    EXPECT_FLOAT_EQ(c_out.red(), 0.4);
    EXPECT_FLOAT_EQ(c_out.green(), 0.6);
    EXPECT_FLOAT_EQ(c_out.blue(), 0.8);
}

TEST(ColorTest, Mul)
{
    Color c1 = {1, 0.2, 0.4};
    Color c2 = {0.9, 1, 0.1};
    Color c_out = c1 * c2;

    EXPECT_FLOAT_EQ(c_out.red(), 0.9);
    EXPECT_FLOAT_EQ(c_out.green(), 0.2);
    EXPECT_FLOAT_EQ(c_out.blue(), 0.04);
}
