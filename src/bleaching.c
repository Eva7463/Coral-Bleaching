// Determine the bleaching temperature, based on the simulated loss of algae.

#include <math.h>
#include "ODE_solver.h"
#include "bleaching.h"

double bleaching(double A0, double r, double k, double T_threshold, double dt, int n, double fraction_remaining) {


    // Calculate the critical algae density below which the coral is considered bleached.
    // The fraction of remaining algae is defined in main.c.
    double A_crit = fraction_remaining * A0;

    // Test temperatures from 30 to 39°C, with a step of 0.01°C.
    for (int i = 0; i <= 900; i++) { // si on augm. la température de 0.1 deg à chaque itération, et qu'on veut atteindre 39 degrés, il faut 900 itérations
    //39-30/0.01 = 900

        double T = 30.0 + i * 0.01;

        // Calculate the final algae density using Euler's method:
        double A = ODE_solver(A0, r, k, T_threshold, T, dt, n);

        // Check if the critical algae density is reached
        if (A <= A_crit) {return T;

        }
    }

    // Return NaN if the critical density is never reached
    return NAN;
}