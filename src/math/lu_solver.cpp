#include "astrosim/math/lu_solver.hpp"
#include <stdexcept>
#include <cmath>

namespace astrosim::math {
namespace {

void require_finite(double value) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Matrix input must be finite");
    }
}

double checked_result(double value) {
    if (!std::isfinite(value)) {
        throw std::overflow_error("Matrix arithmetic exceeded double range");
    }
    return value;
}

}

LUFactor factor(const Matrix& matrix) {
}

Vector solve(const LUFactor& f, const Vector& b) {
}
}
