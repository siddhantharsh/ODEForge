# ODEForge

A command-line C++ toolkit for numerically solving ODEs using multiple integration schemes.

## Supported Solvers
- `euler` — Forward Euler
- `rk4` — 4th-order Runge-Kutta
- `leapfrog` — Symplectic Leapfrog (best for conservative systems)

## Supported ODE Systems
- `sho` — Simple Harmonic Oscillator
- `lorenz` — Lorenz Attractor (chaotic)

## Build
```bash
mkdir build && cd build && cmake .. && make
```

## Usage
```bash
./odeforge --ode lorenz --method rk4 --dt 0.01 --steps 5000 --out results.csv
./odeforge --ode sho --method leapfrog --dt 0.001 --steps 10000
```
Output is CSV to stdout or `--out <file>`.
