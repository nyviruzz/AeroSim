#pragma once

#include "astrosim/math/vector.hpp"

namespace astrosim::visualization
{
struct Point2
{
    double x;
    double y;
};

class OrthographicView
{
public:
    Point2 project(const math::Vector& point) const;
};
}
