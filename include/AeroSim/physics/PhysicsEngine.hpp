#pragma once

#include "AeroSim/core/Types.hpp"

namespace AeroSim::Physics
{
class PhysicsEngine
{
public:
    void Initialize(const Core::Configuration& configuration);
    void Step(double delta_time);
    Core::State GetState() const;
    void SetState(const Core::State& state);
};
}
