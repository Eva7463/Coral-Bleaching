// Function to solve the ODE equation for algae density present in the coral

// A0 = value of symbiont density in a healthy host
// r = daily growth rate of zooxhantellae
// k = heat sensibility coefficient
// T_crit = temperature threshold at which corals start to become stressed (MMM + 1°C)

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "ODE_solver.h"

double ODE_solver(double A0, double r, double k, double T_crit, double T, double dt, int n) {
    double A = A0; // Initialize symbiont density

    for (int i = 0; i < n; i++) {

        double dA_dt;

        if (T > T_crit) {
            dA_dt = r * A * (1 - A/A0) - k * (T - T_crit) * A; // Growth and bleaching effect
        } else {
            dA_dt = r * A * (1 - A/A0); // Only growth effect, when T has not reached T_threshold
        }

        A += dA_dt * dt; // Update symbiont density using Euler's method
    }

    return A;

}