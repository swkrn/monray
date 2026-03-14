#pragma once

#include <optional>
#include <vector>
class Object;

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

    Intersection(const Intersection&) = default;
    Intersection& operator =(const Intersection&) = default;

    bool operator ==(const Intersection &other) const;
};
