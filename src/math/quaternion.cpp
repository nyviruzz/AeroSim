#include "astrosim/math/quaternion.hpp"
#include "astrosim/math/vector.hpp"

class Quarternion {
    private:
        double w_, x_, y_, z_;
    
    public:
        Quarternion() : w_(1.0), x_(0.0), y_(0.0), z_(0.0) {
        }

        Quarternion(double w, double x, double y, double z) : w_(w), x_(x), y_(y), z_(z) {
        }

        Quarternion fromAngleAxis(const Vector& axis, double angle) { // Need Vector.cpp implementation
            double halfAngle = angle / 2.0;
            double sinHalfAngle = sin(halfAngle);
            return Quarternion(cos(halfAngle), axis.x() * sinHalfAngle, axis.y() * sinHalfAngle, axis.z() * sinHalfAngle);
        }

        double norm() const {
            return sqrt(w_ * w_ + x_ * x_ + y_ * y_ + z_ * z_);
        }

        Quarternion normalize() const {
            double n = norm();
            return Quarternion(w_ / n, x_ / n, y_ / n, z_ / n);
        }

        Quarternion conjugate() const {
            return Quarternion(w_, -x_, -y_, -z_);
        }

        Quarternion operator*(const Quarternion& other) const {
            // return Quarternion()
        }
};
