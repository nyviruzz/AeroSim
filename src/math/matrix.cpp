#include "astrosim/math/matrix.hpp"
#include "astrosim/math/vector.hpp"
#include <cstddef>
#include <stdexcept>
#include <limits>
class Matrix {
    private:
        std::size_t rows_;
        std::size_t cols_;
        std::vector<double> data_;
    
    public:
    Matrix(std::size_t rows, std::size_t cols, double fill) : rows_(rows), cols_(cols) {
        if ((rows == 0) || (cols == 0)) {
            throw std::invalid_argument("Matrix dimensions must be greater than zero.");
    }

    if (rows > std::numeric_limits<std::size_t>::max() / cols) {
        throw std::overflow_error("Matrix size is too large.");
    }

    data_.resize(rows * cols, fill);
}

static Matrix identity(std::size_t size) {
    Matrix identity_matrix(size, size, 0.0);
    for (std::size_t i = 0; i < size; ++i) {
        identity_matrix.data_[i*size + i] = 1.0;
    }
    return identity_matrix;
}

std::size_t rows() const {
    return rows_;
}

std::size_t cols() const {
    return cols_;
}

double at(std::size_t r, std::size_t c) const {
    if ((r >= rows_) || (c >= cols_)) {
        throw std::out_of_range("Matrix indices are out of range.");

    }
    return data_[r*cols_ + c];
}

void set(std::size_t r, std::size_t c, double x) {
    if ((r >= rows_) || (c >= cols_)) {
        throw std::out_of_range("Matrix indices are out of range.");
    }
    data_[r*cols_ + c] = x;
}

Matrix operator+(const Matrix& other) const {
    if ((rows_ != other.rows_) || (cols_ != other.cols_)) {
        throw std::invalid_argument("Matrix dimensions mismatch.");
    }
    Matrix result(rows_, cols_, 0.0);
    for (std::size_t r = 0; r < rows_; ++r) {
        for (std::size_t c = 0; c < cols_; ++c) {
            result.data_[r*cols_ + c] = data_[r*cols_ + c] + other.data_[r*cols_ + c]; 
        }
    }
    return result;
}

Matrix operator-(const Matrix& other) const {
    if ((rows_ != other.rows_) || (cols_ != other.cols_)) {
        throw std::invalid_argument("Matrix dimensions mismatch.");
    }
    Matrix result(rows_, cols_, 0.0);
    for (std::size_t r = 0; r < rows_; ++r) {
        for (std::size_t c = 0; c < cols_; ++c) {
            result.data_[r*cols_ + c] = data_[r*cols_ + c] - other.data_[r*cols_ + c];
        }
    }
    return result;
}

Matrix operator*(const Matrix& other) const {
    if (cols_ != other.rows_) {
        throw std::invalid_argument("Matrix dimensions mismatch.");
    }
    Matrix result(rows_, other.cols_, 0.0);
    for (std::size_t r = 0; r < rows_; ++r) {
        for (std::size_t c = 0; c < other.cols_; ++c) {
            for (std::size_t k = 0; k < cols_; ++k) {
                result.data_[r*other.cols_ + c] += data_[r*cols_ + k] * other.data_[k*other.cols_ + c];
            }
        }
    }
    return result;
}

Vector operator*(const Vector& vec) const {
    
}
};