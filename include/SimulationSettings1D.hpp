#pragma once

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

    double sigma = 1.0;
    double center = 0.0;
    double momentum = 0.0;
    PotentialType potential = PotentialType::Box;
    PotentialBounds box;
    double harmonicStrength = 1.0;
    FinitePotentialSettings well;
    FinitePotentialSettings barrier = {0.0, 1.0, 20.0};
};
