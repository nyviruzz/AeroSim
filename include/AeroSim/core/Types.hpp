#pragma once

#include <cstdint>
#include <string>

namespace AeroSim::Core
{
using Timestamp = std::uint64_t;

struct Vector3
{
    double x;
    double y;
    double z;
};

struct Quaternion
{
    double w;
    double x;
    double y;
    double z;
};

struct Transform
{
    Vector3 position;
    Quaternion orientation;
};

struct State
{
    Transform transform;
    Vector3 linear_velocity;
    Vector3 angular_velocity;
};

struct Configuration
{
    std::string name;
};
}
