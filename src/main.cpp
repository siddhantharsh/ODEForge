#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include "odes.hpp"
#include "solvers.hpp"

int main(int argc, char* argv[]) {
    std::string ode_name = "sho";
    std::string method   = "rk4";
    std::string outfile  = "";
    double dt            = 0.01;
    int steps            = 1000;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--ode")    ode_name = argv[++i];
        else if (arg == "--method") method = argv[++i];
        else if (arg == "--dt")     dt = std::stod(argv[++i]);
        else if (arg == "--steps")  steps = std::stoi(argv[++i]);
        else if (arg == "--out")    outfile = argv[++i];
    }

    ODE f = get_ode(ode_name);

    // initial conditions
    State y;
    if (ode_name == "sho")    y = {1.0, 0.0};
    else if (ode_name == "lorenz") y = {1.0, 1.0, 1.0};

    std::ostream* out = &std::cout;
    std::ofstream file;
    if (!outfile.empty()) {
        file.open(outfile);
        out = &file;
    }

    // CSV header
    if (ode_name == "sho")    *out << "t,x,v\n";
    else                       *out << "t,x,y,z\n";

    double t = 0.0;
    for (int i = 0; i < steps; ++i) {
        *out << t;
        for (double val : y) *out << "," << val;
        *out << "\n";

        if      (method == "euler")    y = euler_step(f, y, t, dt);
        else if (method == "rk4")      y = rk4_step(f, y, t, dt);
        else if (method == "leapfrog") y = leapfrog_step(f, y, t, dt);
        else throw std::invalid_argument("Unknown method: " + method);

        t += dt;
    }

    std::cerr << "Done. " << steps << " steps written.\n";
    return 0;
}
