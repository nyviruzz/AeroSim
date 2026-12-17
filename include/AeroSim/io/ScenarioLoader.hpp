#pragma once

#include <string>
#include "AeroSim/core/Types.hpp"

namespace AeroSim::IO
{
class ScenarioLoader
{
public:
    Core::Configuration Load(const std::string& path) const;
    void Save(const std::string& path, const Core::Configuration& configuration) const;
};
}
