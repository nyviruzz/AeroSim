#pragma once

#include <cstddef>
#include <vector>

namespace astrosim::math
{
class Vector
{
public:
    Vector(std::size_t size = 0, double fill = 0.0);
    explicit Vector(const std::vector<double>& values);

    std::size_t size() const;
    double at(std::size_t index) const;
    void set(std::size_t index, double value);

    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    Vector operator*(double scalar) const;
    double dot(const Vector& other) const;
    double norm() const;
    Vector normalized() const;
    Vector cross(const Vector& other) const;

private:
    std::vector<double> values;
};
}
