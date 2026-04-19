#include <cmath>
#include <gtest/gtest.h>

#include "light.hh"
#include "material.hh"
#include "color.hh"

TEST(MaterialTest, DefaultMaterial)
{
    const auto material = Material{};

    ASSERT_EQ(material.color, Color(1, 1, 1));
    ASSERT_FLOAT_EQ(material.ambient, 0.1);
    ASSERT_FLOAT_EQ(material.diffuse, 0.9);
    ASSERT_FLOAT_EQ(material.specular, 0.9);
    ASSERT_FLOAT_EQ(material.shininess, 200.0);
}

TEST(MaterialTest, Eq)
{
    const auto m1 = Material{};
    const Material m2 = m1;

    ASSERT_EQ(m2, m1);
}

TEST(MaterialTest, NotEq)
{
    const auto m1 = Material{};

    Material m2 = m1;
    m2.ambient = 0.5;

    ASSERT_FALSE(m2 == m1);
}

TEST(MaterialTest, Lighting_EyeBetweenLightAndSurface)
{
    const Material m = Material{};
    const Tuple position = Tuple::point(0, 0, 0);

    const Tuple eyev = Tuple::vector(0, 0, -1);
    const Tuple normalv = Tuple::vector(0, 0, -1);

    const Light light = Light{
        Tuple::point(0, 0, -10),
        Color{1, 1, 1},
    };
    const Color result = m.lighting(
        light, position, eyev, normalv, false
    );

    ASSERT_EQ(result, Color(1.9, 1.9, 1.9));
}

TEST(MaterialTest, Lighting_EyeBetweenLightAndSurface_EyeOffset45Degree)
{
    const Material m = Material{};
    const Tuple position = Tuple::point(0, 0, 0);

    const Tuple eyev = Tuple::vector(0, sqrt(2)/2, -sqrt(2)/2);
    const Tuple normalv = Tuple::vector(0, 0, -1);

    const Light light = Light{
        Tuple::point(0, 0, -10),
        Color{1, 1, 1},
    };
    const Color result = m.lighting(
        light, position, eyev, normalv, false
    );

    ASSERT_EQ(result, Color(1.0, 1.0, 1.0));
}

TEST(MaterialTest, Lighting_EyeOppositeSurface_LightOffset45Degree)
{
    const Material m = Material{};
    const Tuple position = Tuple::point(0, 0, 0);

    const Tuple eyev = Tuple::vector(0, 0, -1);
    const Tuple normalv = Tuple::vector(0, 0, -1);

    const Light light = Light{
        Tuple::point(0, 10, -10),
        Color{1, 1, 1},
    };
    const Color result = m.lighting(
        light, position, eyev, normalv, false
    );

    ASSERT_EQ(result, Color(0.7364, 0.7364, 0.7364));
}

TEST(MaterialTest, Lighting_EyeInPathOfReflectionVector)
{
    const Material m = Material{};
    const Tuple position = Tuple::point(0, 0, 0);

    const Tuple eyev = Tuple::vector(0, -sqrt(2)/2, -sqrt(2)/2);
    const Tuple normalv = Tuple::vector(0, 0, -1);

    const Light light = Light{
        Tuple::point(0, 10, -10),
        Color{1, 1, 1},
    };
    const Color result = m.lighting(
        light, position, eyev, normalv, false
    );

    ASSERT_EQ(result, Color(1.6364, 1.6364, 1.6364));
}

TEST(MaterialTest, Lighting_LightBehindSurface)
{
    const Material m = Material{};
    const Tuple position = Tuple::point(0, 0, 0);

    const Tuple eyev = Tuple::vector(0, 0, -1);
    const Tuple normalv = Tuple::vector(0, 0, -1);

    const Light light = Light{
        Tuple::point(0, 0, 10),
        Color{1, 1, 1},
    };
    const Color result = m.lighting(
        light, position, eyev, normalv, false
    );

    ASSERT_EQ(result, Color(0.1, 0.1, 0.1));
}

TEST(MaterialTest, Lighting_SurfaceInShadow)
{
    const Material m = Material{};
    const Tuple position = Tuple::point(0, 0, 0);

    const Tuple eyev = Tuple::vector(0, 0, -1);
    const Tuple normalv = Tuple::vector(0, 0, -1);
    const bool in_shadow = true;

    const Light light = Light{
        Tuple::point(0, 0, -10),
        Color{1, 1, 1},
    };
    const Color result = m.lighting(
        light, position, eyev, normalv, in_shadow
    );

    ASSERT_EQ(result, Color(0.1, 0.1, 0.1));
}
