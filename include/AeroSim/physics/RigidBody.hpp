#pragma once

#include "AeroSim/core/Types.hpp"

namespace AeroSim::Physics
{
class RigidBody
{
public:
    double GetMass() const;
    void SetMass(double mass);
    Core::State GetState() const;
    void SetState(const Core::State& state);
};
}
