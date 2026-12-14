# Schrödinger Equation Solver

A 1D and 2D time-dependent Schrödinger equation solver written in C++. I wrote this as part of my independent study on the Mathematical Foundations of Quantum Mechanics.

## Build and Run
```bash
make
./d
```

## Controls
Use the Controls window to switch between 1D and 2D, set the initial position, momentum and width of the wave packet, and choose a potential (particle in a box, harmonic oscillator, finite square well/finite barrier).

- Space: Start/Pause/Resume the simulation
- R: Reset the simulation and edit the initial conditions

### 2D
- Left Click: Drag to rotate the camera
- Shift + Left Click: Drag to pan
- Scroll Wheel: Zoom in/out
- T: Top-down view
- W: Toggle wireframe mode

## Technical Details
The algorithm I used to solve the time-dependent Schrödinger equation comes from [this paper](https://www.researchgate.net/publication/253168396_A_fast_explicit_algorithm_for_the_time-dependent_Schrodinger_equation) by P. B. Visscher. The core idea behind the algorithm is a leapfrog integration scheme, where the real and imaginary components of the wave function are updated alternately, half a time step apart.
## Copyright

© 2026 Ethan Printz. All rights reserved.
