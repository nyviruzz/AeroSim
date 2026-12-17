#pragma once

#include "AeroSim/core/Types.hpp"

namespace AeroSim::Vehicle
{
class Aircraft
{
public:
    void Initialize(const Core::Configuration& configuration);
    void SetControlInputs(const Core::Configuration& inputs);
    Core::State GetState() const;
    void SetState(const Core::State& state);
};
}
