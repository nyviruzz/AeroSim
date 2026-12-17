#pragma once

#include <cstddef>
#include <vector>

namespace astrosim::parallel
{
std::vector<double> mapValues(std::size_t count);
double sumValues(const std::vector<double>& values);
}
