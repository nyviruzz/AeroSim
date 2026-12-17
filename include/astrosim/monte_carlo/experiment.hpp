#pragma once

#include <cstdint>
#include <vector>

namespace astrosim::monte_carlo
{
struct ExperimentConfig
{
    std::uint64_t runs;
    std::uint64_t seed;
};

class Experiment
{
public:
    explicit Experiment(const ExperimentConfig& configuration);

    std::vector<double> run();
};
}
