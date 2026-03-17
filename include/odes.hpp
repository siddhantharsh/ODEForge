#pragma once

#include <vector>
#include <functional>
#include <string>

using State = std::vector<double>;
using ODE = std::function<State(const State&, double)>;

ODE get_ode(const std::string& name);
