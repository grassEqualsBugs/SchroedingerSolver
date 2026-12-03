#pragma once

#include "SimulationSettings1D.hpp"

struct SimulationSettings2D {
    explicit SimulationSettings2D(double extent = defaultExtent) : x(extent) {}

    SimulationSettings1D x;
    double centerY = 0.0;
    double momentumY = 0.0;
    double wellCenterY = 0.0;
    double barrierCenterY = 0.0;
    double barrierWidthY = 1.0;

    PotentialBounds BarrierYBounds() const {
        return {barrierCenterY - barrierWidthY / 2, barrierCenterY + barrierWidthY / 2};
    }
};
