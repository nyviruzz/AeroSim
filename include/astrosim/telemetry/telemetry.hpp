#pragma once

#include <string>
#include "astrosim/simulation/simulation.hpp"

namespace astrosim::telemetry
{
struct TelemetryRecord
{
    simulation::Sample sample;
};

std::string serialize(const TelemetryRecord& record);
std::vector<TelemetryRecord> parse(const std::string& text);
}
