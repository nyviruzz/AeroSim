#pragma once

#include "AeroSim/core/Types.hpp"

namespace AeroSim::Simulation
{
class Simulator
{
public:
    void Configure(const Core::Configuration& configuration);
    void Start();
    void Pause();
    void Stop();
    void Advance(double delta_time);
    Core::State GetState() const;
};
}
