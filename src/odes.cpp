#include "odes.hpp"
#include <stdexcept>

ODE get_ode(const std::string& name) {
    if (name == "sho") {
        // dx/dt = v, dv/dt = -omega^2 * x  (omega = 1)
        return [](const State& y, double) -> State {
            return { y[1], -y[0] };
        };
    } else if (name == "lorenz") {
        const double sigma = 10.0, rho = 28.0, beta = 8.0 / 3.0;
        return [sigma, rho, beta](const State& y, double) -> State {
            return {
                sigma * (y[1] - y[0]),
                y[0] * (rho - y[2]) - y[1],
                y[0] * y[1] - beta * y[2]
            };
        };
    }
    throw std::invalid_argument("Unknown ODE: " + name);
}
