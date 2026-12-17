#pragma once

#include <cstdint>
#include <vector>
#include "astrosim/motion/passive_motion.hpp"

namespace astrosim::simulation
{
struct SimConfig
{
    double duration_sec;
    double sample_period_sec;
    motion::LabState initial_state;
    std::uint64_t seed;
};

struct Sample
{
    std::uint64_t index;
    double time_sec;
    motion::LabState state;
};

struct SimulationResult
{
    std::vector<Sample> samples;
    bool status;
};

class Simulation
{
public:
    explicit Simulation(const SimConfig& configuration);

    SimulationResult run() const;
    Sample sampleAt(double elapsed_time) const;
};
}
