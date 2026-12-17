#pragma once

#include <cstddef>
#include <vector>
#include "astrosim/math/matrix.hpp"
#include "astrosim/math/vector.hpp"

namespace astrosim::math
{
struct LUFactor
{
    Matrix factors;
    std::vector<std::size_t> permutation;
};

LUFactor factor(const Matrix& matrix);
Vector solve(const LUFactor& factorization, const Vector& right_hand_side);
double residual(const Matrix& matrix, const Vector& solution, const Vector& right_hand_side);
}
