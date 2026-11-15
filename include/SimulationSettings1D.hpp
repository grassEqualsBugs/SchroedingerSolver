#pragma once

enum class PotentialType { Box, Harmonic, SquareWell, Barrier };

struct PotentialBounds {
    double left;
    double right;
};

struct FinitePotentialSettings {
    PotentialBounds bounds;
    double height;
};

struct SimulationSettings1D {
    double sigma = 1.0;
    double center = 0.0;
    double momentum = 0.0;
    PotentialType potential = PotentialType::Box;
    PotentialBounds box = {-8.0, 8.0};
    double harmonicStrength = 1.0;
    FinitePotentialSettings well = {{-4.0, 4.0}, 20.0};
    FinitePotentialSettings barrier = {{-0.5, 0.5}, 20.0};
};
