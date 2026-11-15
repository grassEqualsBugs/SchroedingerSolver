#pragma once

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
    double sigma = 1.0;
    double center = 0.0;
    double momentum = 0.0;
    PotentialType potential = PotentialType::Box;
    PotentialBounds box = {-8.0, 8.0};
    double harmonicStrength = 1.0;
    FinitePotentialSettings well = {0.0, 8.0, 20.0};
    FinitePotentialSettings barrier = {0.0, 1.0, 20.0};
};
