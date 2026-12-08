// A0 = value of symbiont density in a healthy host
// r = annual growth rate of zooxhantellae
// k = heat sensibility coefficient
// T_threshold = temperature threshold at which corals start to bleach (MMM + 1°C)
// T_table = table of temperature values over time
// dt = time step for numerical integration => besoin ou direct dans fonction?

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "ODE_solver.h"

void ODE_solver(double A0, double r, double k, double T_threshold, double T, double dt, int n) {
    double A = A0; // Initialize symbiont density => utile??

    for (int i = 0; i < n; i++) {
        A_table[i] = A;

        double T = only_temp[i]; // Current temperature
        double dA_dt;

        if (T > T_threshold) {
            dA_dt = r * A - k * (T - T_threshold) * A; // Growth and bleaching effect
        } else {
            dA_dt = r * A; // Only growth effect
        }

        A += dA_dt * dt; // Update symbiont density using Euler's method
    }

}

//really not sure about this function... modified too many times check!!


// what is the purpose of the ODE_solver function? The purpose of the ODE_solver function is to simulate the dynamics of symbiont density (A) in a coral host over time, taking into account the effects of temperature on growth and bleaching
// how do we know this is the equation? The equation used in the ODE_solver function is derived from a mathematical model that describes the growth and decline of symbiont density in response to environmental conditions, specifically temperature. The growth term (r * A) represents the natural growth of the symbionts, while the bleaching effect term (- k * (T - T_threshold) * A) accounts for the negative impact of temperatures above a certain threshold (T_threshold) on symbiont density.
// test de commit 