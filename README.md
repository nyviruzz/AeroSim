# AstroSim 6DOF

AstroSim 6DOF is a C++20 scientific visualization of a passive, freely drifting laboratory object in an idealized microgravity room.

This project is a teaching and verification prototype for six degrees of freedom: three independent position coordinates and three independent orientation coordinates. It is not operational spacecraft software or flight dynamics software.

## Project Scope

AstroSim uses:

- A fictional scientific object with constant mass and spherical inertia
- A fixed laboratory reference frame
- Analytic constant-velocity translation
- Constant-rate rotation about a fixed unit axis
- Synthetic position observations
- Monte Carlo, statistics, and concurrency experiments
- Exported telemetry and orthographic SVG visualization

The model does not include propulsion, guidance, control, collision detection, atmospheric models, orbital trajectory models, hardware interfaces, or real vehicle parameters.

## Repository Structure

```text
include/astrosim/
  frames/           Coordinate frame declarations
  integrator/       Scalar numerical integration declarations
  math/             Vector, matrix, quaternion, and linear solver declarations
  monte_carlo/      Monte Carlo experiment declarations
  motion/           Laboratory state and passive motion declarations
  observation/      Synthetic observation declarations
  parallel/         Parallel execution declarations
  simulation/       Simulation clock and result declarations
  statistics/       Statistics declarations
  telemetry/        CLI and result export declarations
  visualization/    Orthographic projection declarations

src/
  frames/
  integrator/
  math/
  monte_carlo/
  motion/
  observation/
  parallel/
  simulation/
  statistics/
  telemetry/
  visualization/

tests/               Test source files
AstroSim_6DOF_Technical_Specification (1).pdf
```

## Requirements

- A C++20-capable compiler
- CMake
- CTest
- Git
- Visual Studio Code with C/C++ and CMake Tools extensions is recommended

## Building

CMake configuration is planned and must be added before the commands below can build the project.

Configure and build the project from the repository root:

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

Run the test suite:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

For a Release build:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

## Numerical Conventions

- Real-valued calculations use `double`.
- Public inputs must be finite; NaN and infinity are rejected.
- SI units are used internally:
  - metres for position
  - seconds for time
  - kilograms for mass
  - radians for angles
- Numeric comparisons use explicit absolute and relative tolerances.
- Invalid dimensions throw `std::invalid_argument`.
- Invalid collection indices throw `std::out_of_range`.

## Core Libraries

- `Vector`: general-length and 3D vector operations
- `Matrix`: rectangular matrix operations and shape validation
- `LUFactor` and linear solver: partial-pivot LU factorization and system solving
- `Quaternion`: unit orientation, composition, conjugation, and vector rotation
- `CoordinateFrame`: conversion between laboratory and local coordinates
- `LabState` and `PassiveMotion`: analytic pose and passive drift
- `Simulation`: timestamped ground-truth samples
- `ObservationModel`: reproducible synthetic observations
- `Statistics`: mean, variance, RMSE, quantiles, and confidence intervals
- `Monte Carlo`: repeated synthetic trials
- `ThreadPool`: optional parallel trial execution
- `Telemetry` and visualization: CSV/manifest export and orthographic SVG output

## Verification

The implementation should be verified against analytic fixtures and independent tests, including:

- Vector dot, norm, and cross-product results
- Matrix shape and multiplication behavior
- LU residuals and singular matrices
- Quaternion rotation and orientation equivalence
- Coordinate-frame point and direction conversions
- Passive-motion position and energy preservation
- Euler and RK4 convergence
- Observation repeatability and missing-data behavior
- Serial and parallel trial equivalence
- Export schema and unit correctness

## Development Status

This repository currently contains the public declaration and source placeholders defined for the AstroSim 6DOF implementation plan. Implementations and tests are added incrementally according to the technical reference.

## Limitations

AstroSim is a simplified, idealized scientific visualization. Its analytic motion model does not represent real spacecraft dynamics. Neither successful tests nor a successful build validate the software for operational, navigation, guidance, or flight use.
