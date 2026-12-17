#pragma once

#include <functional>
#include <vector>

namespace astrosim::integrator
{
using ScalarODE = std::function<double(double, double)>;

struct ScalarSample
{
    double time;
    double value;
};

class EulerStepper
{
public:
    double step(const ScalarODE& ode, double time, double value, double step_size) const;
};

class RK4Stepper
{
public:
    double step(const ScalarODE& ode, double time, double value, double step_size) const;
};

std::vector<ScalarSample> integrate(const ScalarODE& ode, double start_time, double start_value,
                                    double end_time, double step_size);
}
