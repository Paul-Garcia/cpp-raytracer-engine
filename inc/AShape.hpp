#pragma once
#include "IShape.hpp"

class AShape : virtual public IShape
{
public:
    Math::Vector3D color;
    Math::Point3D center;
    Math::Point3D intersection;
    Math::Vector3D n_i;
    double cos_l;
    AShape() {};
    virtual ~AShape() {};
};
