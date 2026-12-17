#pragma once

#include <cstdint>
#include <optional>
#include "astrosim/math/vector.hpp"
#include "astrosim/simulation/simulation.hpp"

namespace astrosim::observation
{
struct ObservationConfig
{
    double sigma;
    math::Vector bias;
    double missing_rate;
};

struct Observation
{
    std::uint64_t index;
    double time_sec;
    std::optional<math::Vector> position;
};

class ObservationModel
{
public:
    ObservationModel(const ObservationConfig& configuration, std::uint64_t seed);

    Observation measure(const simulation::Sample& sample);
    void reset(std::uint64_t seed);
};
}
