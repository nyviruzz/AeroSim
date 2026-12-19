#include "astrosim/math/quaternion.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace astrosim::math {
namespace {

void require_finite(double value) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Quaternion input must be finite");
    }
}

double checked_result(double value) {
    if (!std::isfinite(value)) {
        throw std::overflow_error("Quaternion arithmetic exceeded double range");
    }
    return value;
}

} // namespace

Quaternion::Quaternion()
    : w_(1.0), x_(0.0), y_(0.0), z_(0.0) {
}

Quaternion::Quaternion(double w, double x, double y, double z)
    : w_(w), x_(x), y_(y), z_(z) {
    require_finite(w_);
    require_finite(x_);
    require_finite(y_);
    require_finite(z_);
}

Quaternion Quaternion::fromAxisAngle(const Vector& axis, double angle) {
    if (axis.size() != 3) {
        throw std::invalid_argument("Rotation axis must be 3D");
    }
    require_finite(angle);

    double scale = 0.0;
    for (std::size_t i = 0; i < 3; ++i) {
        scale = std::max(scale, std::abs(axis.at(i)));
    }
    if (scale == 0.0) {
        throw std::invalid_argument("Rotation axis must be nonzero");
    }

    Vector unit(3);
    for (std::size_t i = 0; i < 3; ++i) {
        unit.set(i, axis.at(i) / scale);
    }
    unit = unit.normalized();

    const double half_angle = angle * 0.5;
    const double sine = std::sin(half_angle);
    return Quaternion(
        std::cos(half_angle),
        checked_result(unit.at(0) * sine),
        checked_result(unit.at(1) * sine),
        checked_result(unit.at(2) * sine)
    );
}

double Quaternion::w() const {
    return w_;
}

double Quaternion::x() const {
    return x_;
}

double Quaternion::y() const {
    return y_;
}

double Quaternion::z() const {
    return z_;
}

double Quaternion::norm() const {
    double result = 0.0;
    result = std::hypot(result, w_);
    result = std::hypot(result, x_);
    result = std::hypot(result, y_);
    result = std::hypot(result, z_);
    return checked_result(result);
}

Quaternion Quaternion::normalized() const {
    const double length = norm();
    if (length == 0.0) {
        throw std::domain_error("Cannot normalize a zero quaternion");
    }
    return Quaternion(
        checked_result(w_ / length),
        checked_result(x_ / length),
        checked_result(y_ / length),
        checked_result(z_ / length)
    );
}

Quaternion Quaternion::conjugate() const {
    return Quaternion(w_, -x_, -y_, -z_);
}

Quaternion Quaternion::operator*(const Quaternion& other) const {
    return Quaternion(
        checked_result(w_ * other.w_ - x_ * other.x_ - y_ * other.y_ - z_ * other.z_),
        checked_result(w_ * other.x_ + x_ * other.w_ + y_ * other.z_ - z_ * other.y_),
        checked_result(w_ * other.y_ - x_ * other.z_ + y_ * other.w_ + z_ * other.x_),
        checked_result(w_ * other.z_ + x_ * other.y_ - y_ * other.x_ + z_ * other.w_)
    );
}

Vector Quaternion::rotate(const Vector& vector) const {
    if (vector.size() != 3) {
        throw std::invalid_argument("Quaternion rotation requires a 3D vector");
    }

    Quaternion unit = normalized();
    const double ux = unit.x_;
    const double uy = unit.y_;
    const double uz = unit.z_;
    const double vx = vector.at(0);
    const double vy = vector.at(1);
    const double vz = vector.at(2);

    const double tx = checked_result(2.0 * (uy * vz - uz * vy));
    const double ty = checked_result(2.0 * (uz * vx - ux * vz));
    const double tz = checked_result(2.0 * (ux * vy - uy * vx));

    return Vector(std::vector<double>{
        checked_result(vx + unit.w_ * tx + uy * tz - uz * ty),
        checked_result(vy + unit.w_ * ty + uz * tx - ux * tz),
        checked_result(vz + unit.w_ * tz + ux * ty - uy * tx)
    });
}

bool Quaternion::sameOrientation(const Quaternion& other, double tolerance) const {
    require_finite(tolerance);
    if (tolerance < 0.0) {
        throw std::invalid_argument("Tolerance must be nonnegative");
    }

    Quaternion a = normalized();
    Quaternion b = other.normalized();
    const double direct = std::abs(a.w_ - b.w_)
        + std::abs(a.x_ - b.x_)
        + std::abs(a.y_ - b.y_)
        + std::abs(a.z_ - b.z_);
    const double inverse = std::abs(a.w_ + b.w_)
        + std::abs(a.x_ + b.x_)
        + std::abs(a.y_ + b.y_)
        + std::abs(a.z_ + b.z_);
    return std::min(direct, inverse) <= tolerance;
}

} // namespace astrosim::math
