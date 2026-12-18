#pragma once

#include "Gaussian.hpp"
#include <vector>

inline constexpr float defaultExtent = 8.0f;

enum class PotentialType { Box, Harmonic, SquareWell, Barrier };

struct PotentialBounds {
    double left;
    double right;
};

struct FinitePotentialSettings {
    double center;
    double width;
    double height;
};

struct SimulationSettings1D {
    explicit SimulationSettings1D(double extent = defaultExtent)
        : box{-extent, extent}, well{0.0, extent, 20.0} {}

    std::vector<Gaussian> packets{Gaussian{}};
    PotentialType potential = PotentialType::Box;
    PotentialBounds box;
    double harmonicStrength = 1.0;
    FinitePotentialSettings well;
    FinitePotentialSettings barrier = {0.0, 1.0, 20.0};
};
