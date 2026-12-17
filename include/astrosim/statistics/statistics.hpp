#pragma once

#include "astrosim/math/vector.hpp"

namespace astrosim::statistics
{
struct Interval
{
    double lower;
    double upper;
};

double mean(const math::Vector& values);
double sampleVariance(const math::Vector& values);
double stddev(const math::Vector& values);
double rmse(const math::Vector& errors);
double quantile(const math::Vector& values, double probability);
Interval meanInterval95(const math::Vector& values);
}
