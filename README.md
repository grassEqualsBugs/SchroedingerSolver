# Quantum Simulation

Minimal Raylib scene for a two-dimensional quantum simulation, based on RaylibTemplate.
The domain lies in the x/y plane. The camera orbits in 3D, leaving z available for future height plots.

## Build and run

On macOS, run `make`, then `./d`.

## Controls

- Left drag: orbit.
- Shift + left drag, right drag, or middle drag: pan.
- Scroll: zoom.
- T: top-down view.
- R: reset camera.
- Escape: close.

The scene contains a grid and coordinate axes. No quantum evolution is implemented yet.

To export the initial view and exit: `./d --screenshot scene.png`.
