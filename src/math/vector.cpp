#include "astrosim/math/vector.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace astrosim::math {
namespace {

// Validate public numerical inputs before using or storing them.
void require_finite(double x) {
    if (!std::isfinite(x)) {
        throw std::invalid_argument("Vector input must be finite");
    }
}

void require_same_size(const Vector& a, const Vector& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vector dimensions must match");
    }
}

// Do not let arithmetic overflow introduce non-finite entries/results.
double checked_result(double x) {
    if (!std::isfinite(x)) {
        throw std::overflow_error("Vector arithmetic exceeded double range");
    }
    return x;
}

double checked_product(double a, double b) {
    return checked_result(a * b);
}

double checked_difference(double a, double b) {
    return checked_result(a - b);
}

} // namespace

Vector::Vector(std::size_t n, double fill) {
    require_finite(fill);
    values.assign(n, fill);
}

Vector::Vector(const std::vector<double>& v) {
    for (double x : v) {
        require_finite(x);
    }
    values = v;
}

std::size_t Vector::size() const {
    return values.size();
}

double Vector::at(std::size_t i) const {
    return values.at(i);
}

void Vector::set(std::size_t i, double x) {
    double& entry = values.at(i);
    require_finite(x);
    entry = x;
}

Vector Vector::operator+(const Vector& other) const {
    require_same_size(*this, other);
    Vector result(size(), 0.0);
    for (std::size_t i = 0; i < size(); ++i) {
        result.values[i] = checked_result(values[i] + other.values[i]);
    }
    return result;
}

Vector Vector::operator-(const Vector& other) const {
    require_same_size(*this, other);
    Vector result(size(), 0.0);
    for (std::size_t i = 0; i < size(); ++i) {
        result.values[i] = checked_result(values[i] - other.values[i]);
    }
    return result;
}

Vector Vector::operator*(double s) const {
    require_finite(s);
    Vector result(size(), 0.0);
    for (std::size_t i = 0; i < size(); ++i) {
        result.values[i] = checked_result(values[i] * s);
    }
    return result;
}

double Vector::dot(const Vector& other) const {
    require_same_size(*this, other);
    double sum = 0.0;
    for (std::size_t i = 0; i < size(); ++i) {
        sum = checked_result(std::fma(values[i], other.values[i], sum));
    }
    return sum;
}

double Vector::norm() const {
    // hypot avoids prematurely overflowing or underflowing x*x.
    double length = 0.0;
    for (double x : values) {
        length = checked_result(std::hypot(length, x));
    }
    return length;
}

Vector Vector::normalized() const {
    // Scale first so very large and very small nonzero vectors
    // can be normalized without forming an unrepresentable norm.
    double scale = 0.0;
    for (double x : values) {
        scale = std::max(scale, std::abs(x));
    }
    if (scale == 0.0) {
        throw std::domain_error("Cannot normalize a zero or empty vector");
    }

    Vector result(size(), 0.0);
    for (std::size_t i = 0; i < size(); ++i) {
        result.values[i] = values[i] / scale;
    }
    const double length = result.norm();
    for (double& x : result.values) {
        x = checked_result(x / length);
    }
    return result;
}

Vector Vector::cross(const Vector& other) const {
    if (size() != 3 || other.size() != 3) {
        throw std::invalid_argument("Cross product requires two 3D vectors");
    }
    return Vector(std::vector<double>{
        checked_difference(
            checked_product(values[1], other.values[2]),
            checked_product(values[2], other.values[1])
        ),
        checked_difference(
            checked_product(values[2], other.values[0]),
            checked_product(values[0], other.values[2])
        ),
        checked_difference(
            checked_product(values[0], other.values[1]),
            checked_product(values[1], other.values[0])
        )
    });
}

} // namespace astrosim::math
