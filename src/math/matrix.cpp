#include "astrosim/math/matrix.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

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

Matrix::Matrix(std::size_t rows, std::size_t columns, double fill)
    : rows_(rows), columns_(columns), values() {
    if (rows == 0 || columns == 0) {
        throw std::invalid_argument("Matrix dimensions must be greater than zero");
    }
    if (rows > std::numeric_limits<std::size_t>::max() / columns) {
        throw std::overflow_error("Matrix size is too large");
    }

    require_finite(fill);
    values.assign(rows * columns, fill);
}

Matrix Matrix::identity(std::size_t size) {
    Matrix result(size, size, 0.0);
    for (std::size_t i = 0; i < size; ++i) {
        result.values[i * size + i] = 1.0;
    }
    return result;
}

std::size_t Matrix::rows() const {
    return rows_;
}

std::size_t Matrix::columns() const {
    return columns_;
}

double Matrix::at(std::size_t row, std::size_t column) const {
    if (row >= rows_ || column >= columns_) {
        throw std::out_of_range("Matrix index is out of range");
    }
    return values[row * columns_ + column];
}

void Matrix::set(std::size_t row, std::size_t column, double value) {
    if (row >= rows_ || column >= columns_) {
        throw std::out_of_range("Matrix index is out of range");
    }
    require_finite(value);
    values[row * columns_ + column] = value;
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows_ != other.rows_ || columns_ != other.columns_) {
        throw std::invalid_argument("Matrix dimensions must match");
    }

    Matrix result(rows_, columns_);
    for (std::size_t i = 0; i < values.size(); ++i) {
        result.values[i] = checked_result(values[i] + other.values[i]);
    }
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows_ != other.rows_ || columns_ != other.columns_) {
        throw std::invalid_argument("Matrix dimensions must match");
    }

    Matrix result(rows_, columns_);
    for (std::size_t i = 0; i < values.size(); ++i) {
        result.values[i] = checked_result(values[i] - other.values[i]);
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (columns_ != other.rows_) {
        throw std::invalid_argument("Matrix dimensions must match for multiplication");
    }

    Matrix result(rows_, other.columns_);
    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t column = 0; column < other.columns_; ++column) {
            double sum = 0.0;
            for (std::size_t k = 0; k < columns_; ++k) {
                sum = checked_result(
                    sum + values[row * columns_ + k]
                        * other.values[k * other.columns_ + column]
                );
            }
            result.values[row * other.columns_ + column] = sum;
        }
    }
    return result;
}

Vector Matrix::operator*(const Vector& vector) const {
    if (columns_ != vector.size()) {
        throw std::invalid_argument("Matrix and vector dimensions must match");
    }

    Vector result(rows_);
    for (std::size_t row = 0; row < rows_; ++row) {
        double sum = 0.0;
        for (std::size_t column = 0; column < columns_; ++column) {
            sum = checked_result(
                sum + values[row * columns_ + column] * vector.at(column)
            );
        }
        result.set(row, sum);
    }
    return result;
}

Matrix Matrix::operator*(double scalar) const {
    require_finite(scalar);
    Matrix result(rows_, columns_);
    for (std::size_t i = 0; i < values.size(); ++i) {
        result.values[i] = checked_result(values[i] * scalar);
    }
    return result;
}

Matrix Matrix::transpose() const {
    Matrix result(columns_, rows_);
    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t column = 0; column < columns_; ++column) {
            result.values[column * rows_ + row] =
                values[row * columns_ + column];
        }
    }
    return result;
}

} 
