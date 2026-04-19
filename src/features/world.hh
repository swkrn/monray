#pragma once

#include "color.hh"
#include "intersection.hh"
#include "light.hh"
#include "object.hh"
#include "sphere.hh"
#include "transform.hh"
#include "tuple.hh"

#include <memory>
#include <optional>
#include <vector>

class World
{
public:
    std::vector<std::unique_ptr<Object>> objects;
    std::optional<Light> light_source;

    World();

    static World create_default()
    {
        auto w = World{};

        auto light = Light{
            Tuple::point(-10, 10, -10),
            Color{1, 1, 1},
        };

        auto s1 = Sphere{};
        s1.material.color = Color{0.8, 1.0, 0.6};
        s1.material.diffuse = 0.7;
        s1.material.specular = 0.2;

        auto s2 = Sphere{};
        s2.transform = Transform::scaling(0.5, 0.5, 0.5);

        w.objects.push_back(std::make_unique<Sphere>(s1));
        w.objects.push_back(std::make_unique<Sphere>(s2));
        w.light_source = light;

        return w;
    }

    std::vector<Intersection> intersect_world(const Ray &ray) const;
    Color shade_hit(const Computation &comps) const;

    Color color_at(const Ray &ray) const;
    bool is_shadowed(const Tuple &point) const;
};
