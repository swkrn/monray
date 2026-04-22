#include "object.hh"

class TestShape : public Object
{
public:
    mutable Ray saved_ray;

    TestShape();

    Tuple local_normal_at(const Tuple &local_point) const override;

    bool operator==(const Object &other) const override;

private:
    std::vector<Intersection> local_intersect(const Ray &local_ray) const override;
};
