#include "solvers.hpp"

// helper: y + dt * k
static State add_scaled(const State& y, const State& k, double dt) {
    State result(y.size());
    for (size_t i = 0; i < y.size(); ++i)
        result[i] = y[i] + dt * k[i];
    return result;
}

State euler_step(const ODE& f, const State& y, double t, double dt) {
    return add_scaled(y, f(y, t), dt);
}

State rk4_step(const ODE& f, const State& y, double t, double dt) {
    State k1 = f(y, t);
    State k2 = f(add_scaled(y, k1, dt / 2), t + dt / 2);
    State k3 = f(add_scaled(y, k2, dt / 2), t + dt / 2);
    State k4 = f(add_scaled(y, k3, dt), t + dt);

    State result(y.size());
    for (size_t i = 0; i < y.size(); ++i)
        result[i] = y[i] + (dt / 6.0) * (k1[i] + 2*k2[i] + 2*k3[i] + k4[i]);
    return result;
}

// Leapfrog: splits state as [positions... | velocities...]
// For SHO: [x, v] → kick-drift-kick
State leapfrog_step(const ODE& f, const State& y, double t, double dt) {
    size_t half = y.size() / 2;
    State k1 = f(y, t);

    // half-kick velocities
    State y_half = y;
    for (size_t i = half; i < y.size(); ++i)
        y_half[i] += 0.5 * dt * k1[i];

    // full-drift positions
    State y_drift = y_half;
    for (size_t i = 0; i < half; ++i)
        y_drift[i] += dt * y_half[i + half];

    // half-kick velocities again
    State k2 = f(y_drift, t + dt);
    for (size_t i = half; i < y.size(); ++i)
        y_drift[i] += 0.5 * dt * k2[i];

    return y_drift;
}
