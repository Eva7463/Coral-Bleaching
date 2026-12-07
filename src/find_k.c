#include <stdio.h>
#include "ODE_solver.h"

double find_k(double *only_dens) { //besoin d'autre chose?
    // 30°C under T_crit so no bleaching => reference => A0
    // T_crti defined as entry function or found inside function with critical_T?
    // IT modify read_file so that it reads separately for Eilat and Al Wahjl (gonna be easier here IT)
    // read article to find out if time stamps for experiment
    // 2 for loops, 1 outside to test values of k, one inside to test those k for each of our temperatures.
        // then we match the A final found at each step by our k to the real value from our data and pick the best match I guess
        // RMSE(k)?
    for (double k = 0; k < 2.0; k + 1e-4) {
        for (int T = 30; T < 40; T + 3) {

        }
    }
}