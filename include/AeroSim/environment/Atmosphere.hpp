#pragma once

#include "AeroSim/core/Types.hpp"

namespace AeroSim::Environment
{
class Atmosphere
{
public:
    void Initialize(const Core::Configuration& configuration);
    double GetDensity(const Core::Vector3& position) const;
    Core::Vector3 GetWind(const Core::Vector3& position) const;
};
}
