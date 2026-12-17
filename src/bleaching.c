// Determine the bleaching temperature, based on the simulated loss of algae.

#include <math.h>
#include "ODE_solver.h"
#include "bleaching.h"
#include "constants.h"

double bleaching(double A0, double r, double k, double T_threshold, double dt, int n, double fraction_remaining) {  // fraction_remaining = fraction of algae left in coral when it is bleached; rest are the same entries as in ODE_solver.c
    // Calculate the critical algae density below which the coral is considered bleached.
    // The fraction of remaining algae is defined in main.c.
    double A_crit = fraction_remaining * A0;
    // Test temperatures from 30 to 39°C, with a step of 0.01°C.
    for (int i = 0; i <= BLEACHING_T_STEPS; i++) {

        double T = BLEACHING_T_MIN + i * BLEACHING_T_STEP;

        // Calculate the final algae density using Euler's method, over 72 hours
        double A = ODE_solver(A0, r, k, T_threshold, T, dt, n);

        // Check if the critical algae density is reached
        if (A <= A_crit) {
            return T;
        }
    }

    // Return NaN if the critical density is never reached
    return NAN;
}