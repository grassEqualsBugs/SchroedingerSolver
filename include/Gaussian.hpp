#pragma once

#include <cmath>
#include <complex>

struct Gaussian {
    double centerX = 0, centerY = 0;
    double momentumX = 0, momentumY = 0;
    double sigma = 1.0;
    double amplitude = 1.0;
    double phase = 0;

    std::complex<double> Value(double x, double y=0) const {
        x -= centerX;
        y -= centerY;
        double envelope = std::exp(-(x*x+y*y)/(4*sigma*sigma));
        return std::polar(amplitude*envelope, momentumX*x+momentumY*y+phase);
    }
};
