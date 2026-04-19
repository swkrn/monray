#pragma once

#include "tuple.hh"
#include "ray.hh"

#include <functional>
#include <optional>
#include <vector>
class Object;

struct Computation
{
    float t;
    std::reference_wrapper<const Object> object;
    Tuple point;
    Tuple eyev;
    Tuple normalv;
    bool inside;
    bool in_shadow;
    Tuple over_point;
};

class Intersection
{
public:
    float t;
    std::reference_wrapper<const Object> object;

    Intersection(float t, const Object &object);

    static std::optional<Intersection> hit(const std::vector<Intersection> &xs)
    {
        std::optional<Intersection> hit = std::nullopt;
        for (const auto &i : xs)
        {
            if (i.t > 0 && (!hit.has_value() || i.t < hit->t))
                hit = i;
        }
        return hit;
    }

    bool operator ==(const Intersection &other) const;

    Computation prepare_computation(const Ray &ray) const;
};
