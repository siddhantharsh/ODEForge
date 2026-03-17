#pragma once
#include "odes.hpp"

State euler_step(const ODE& f, const State& y, double t, double dt);
State rk4_step(const ODE& f, const State& y, double t, double dt);
State leapfrog_step(const ODE& f, const State& y, double t, double dt);
