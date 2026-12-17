#pragma once

#include "astrosim/math/matrix.hpp"
#include "astrosim/math/quaternion.hpp"
#include "astrosim/math/vector.hpp"

namespace astrosim::frames
{
class CoordinateFrame
{
public:
    CoordinateFrame(const math::Vector& origin, const math::Quaternion& orientation);

    math::Vector toLabPoint(const math::Vector& local_point) const;
    math::Vector toLocalPoint(const math::Vector& lab_point) const;
    math::Vector toLabDirection(const math::Vector& local_direction) const;
    math::Vector toLocalDirection(const math::Vector& lab_direction) const;
    math::Matrix rotationMatrix() const;
};
}
