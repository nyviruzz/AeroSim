#pragma once

#include "astrosim/math/vector.hpp"

namespace astrosim::math
{
class Quaternion
{
public:
    Quaternion();
    Quaternion(double w, double x, double y, double z);

    static Quaternion fromAxisAngle(const Vector& axis, double angle);
    double w() const;
    double x() const;
    double y() const;
    double z() const;
    double norm() const;
    Quaternion normalized() const;
    Quaternion conjugate() const;
    Quaternion operator*(const Quaternion& other) const;
    Vector rotate(const Vector& vector) const;
    bool sameOrientation(const Quaternion& other, double tolerance) const;

private:
    double w_;
    double x_;
    double y_;
    double z_;
};
}
