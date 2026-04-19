#include "world.hh"
#include "color.hh"
#include "intersection.hh"
#include "ray.hh"

#include <algorithm>
#include <cassert>
#include <optional>
#include <vector>

World::World()
    : objects{}, light_source{std::nullopt} {}

std::vector<Intersection> World::intersect_world(const Ray &ray) const
{
    std::vector<Intersection> world_xs;

    for (const auto &object : objects)
    {
        std::vector<Intersection> xs = object->intersect(ray);
        world_xs.insert(world_xs.end(), xs.begin(), xs.end());
    }

    std::sort(
        world_xs.begin(),
        world_xs.end(),
        [](const Intersection &a, const Intersection &b) {
            return a.t < b.t;
        }
    );

    return world_xs;
}

Color World::shade_hit(const Computation &comps) const
{
    assert(light_source.has_value());
    return comps.object.get().material.lighting(
        *light_source,
        comps.over_point,
        comps.eyev,
        comps.normalv,
        is_shadowed(comps.over_point)
    );
}

Color World::color_at(const Ray &ray) const
{
    const std::vector<Intersection> world_xs = intersect_world(ray);
    const std::optional<Intersection> hit = Intersection::hit(world_xs);
    if (!hit.has_value())
    {
        return Color::black();
    }
    const Computation comps = hit->prepare_computation(ray);
    const Color color = shade_hit(comps);
    return color;
}

bool World::is_shadowed(const Tuple &point) const
{
    if (!light_source.has_value())
    {
        return true;
    }
    const Tuple v = light_source->position - point;

    const float distance = v.magnitude();
    const Tuple direction = v.normalize();

    const Ray ray = Ray{
        point,
        direction
    };

    const std::vector<Intersection> intersections = intersect_world(ray);
    const std::optional<Intersection> hit = Intersection::hit(intersections);

    return hit.has_value() && hit->t < distance;
}
