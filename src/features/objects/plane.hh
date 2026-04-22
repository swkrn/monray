#include "object.hh"

class Plane : public Object
{
public:
    Plane();

    std::vector<Intersection> local_intersect(const Ray &local_ray) const override;

    bool operator==(const Object &other) const override;

private:
    Tuple local_normal_at(const Tuple &local_point) const override;
};
