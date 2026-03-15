#include "camera.hh"
#include "canvas.hh"
#include "color.hh"
#include "light.hh"
#include "material.hh"
#include "sphere.hh"
#include "transform.hh"
#include "tuple.hh"
#include "world.hh"

#include <memory>
#include <optional>
#include <string>
#include <fstream>


int main()
{
    auto floor = Sphere{};
    floor.transform = Transform::scaling(10, 0.01, 10);
    floor.material = Material{};
    floor.material.color = Color{1, 0.9, 0.9};
    floor.material.specular = 0;

    auto left_wall = Sphere{};
    left_wall.transform =
        Transform::translation(0, 0, 5) *
        Transform::rotation_y(-M_PI_4) *
        Transform::rotation_x(M_PI_2) *
        Transform::scaling(10, 0.01, 10);
    left_wall.material = floor.material;

    auto right_wall = Sphere{};
    right_wall.transform =
        Transform::translation(0, 0, 5) *
        Transform::rotation_y(M_PI_4) *
        Transform::rotation_x(M_PI_2) *
        Transform::scaling(10, 0.01, 10);
    right_wall.material = floor.material;

    auto middle = Sphere{};
    middle.transform = Transform::translation(-0.5, 1, 0.5);
    middle.material = Material{};
    middle.material.color = Color{0.1, 1, 0.5};
    middle.material.diffuse = 0.7;
    middle.material.specular = 0.3;

    auto right = Sphere{};
    right.transform =
        Transform::translation(1.5, 0.5, -0.5) *
        Transform::scaling(0.5, 0.5, 0.5);
    right.material = Material{};
    right.material.color = Color{0.5, 1, 0.1};
    right.material.diffuse = 0.7;
    right.material.specular = 0.3;

    auto left = Sphere{};
    left.transform =
        Transform::translation(-1.5, 0.33, -0.75) *
        Transform::scaling(0.33, 0.33, 0.33);
    left.material = Material{};
    left.material.color = Color{1, 0.8, 0.1};
    left.material.diffuse = 0.7;
    left.material.specular = 0.3;

    auto world = World{};
    world.light_source = Light{
        Tuple::point(-10, 10, -10),
        Color{1, 1, 1},
    };

    world.objects.push_back(std::make_unique<Sphere>(floor));
    world.objects.push_back(std::make_unique<Sphere>(left_wall));
    world.objects.push_back(std::make_unique<Sphere>(right_wall));

    world.objects.push_back(std::make_unique<Sphere>(middle));
    world.objects.push_back(std::make_unique<Sphere>(left));
    world.objects.push_back(std::make_unique<Sphere>(right));

    auto camera = Camera{2'560, 1'440, M_PI / 3};
    camera.transform = Transform::view_transform(
        Tuple::point(0, 1.5, -5),
        Tuple::point(0, 1, 0),
        Tuple::vector(0, 1, 0)
    );

    const Canvas canvas = camera.render(world);

    const std::string ppm = canvas.to_ppm();
    std::ofstream("plot.ppm") << ppm;

    return 0;
}
