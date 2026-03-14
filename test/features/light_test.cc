#include <gtest/gtest.h>
#include "color.hh"
#include "light.hh"
#include "tuple.hh"

TEST(LightTest, Constructor)
{
    const auto intensity = Color{1, 1, 1};
    const auto position = Tuple::point(0, 0, 0);

    const auto light = Light{position, intensity};

    ASSERT_EQ(light.position, position);
    ASSERT_EQ(light.intensity, intensity);
}
