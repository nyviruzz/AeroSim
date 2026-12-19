#pragma once

#include <cstddef>
#include <vector>
#include "astrosim/math/vector.hpp"

namespace astrosim::math
{
class Matrix
{
public:
    Matrix(std::size_t rows, std::size_t columns, double fill = 0.0);

    static Matrix identity(std::size_t size);
    std::size_t rows() const;
    std::size_t columns() const;
    double at(std::size_t row, std::size_t column) const;
    void set(std::size_t row, std::size_t column, double value);

    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Vector operator*(const Vector& vector) const;
    Matrix operator*(double scalar) const;
    Matrix transpose() const;

private:
    std::size_t rows_;
    std::size_t columns_;
    std::vector<double> values;
};
}
