#pragma once

#include "astrosim/math/quaternion.hpp"
#include "astrosim/math/vector.hpp"

namespace astrosim::motion
{
struct LabState
{
    math::Vector position;
    math::Quaternion orientation;
    math::Vector velocity;
    math::Vector spin_axis;
    double spin_rate;
};

class PassiveMotion
{
public:
    explicit PassiveMotion(const LabState& initial);

    LabState sample(double time) const;
    double kineticEnergy(double mass, double inertia) const;
};
}
