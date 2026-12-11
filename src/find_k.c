#include <stdio.h>
#include "ODE_solver.h"
#include <math.h>
#include "find_k.h"

double find_k(double *only_dens, double T_Threshold, double r, double dt, int n, FILE *error_file, char *site, char *species) { //besoin d'autre chose? 
    // 30°C under T_crit so no bleaching => reference => A0
    // T_crti defined as entry function or found inside function with critical_T?
    // IT modify read_file so that it reads separately for Eilat and Al Wahjl (gonna be easier here IT)
    // read article to find out if time stamps for experiment
    // 2 for loops, 1 outside to test values of k, one inside to test those k for each of our temperatures.
        // then we match the A final found at each step by our k to the real value from our data and pick the best match I guess
        // RMSE(k)?
    double A0 = only_dens[0];
    double best_k = 0.0;
    double RMSE_best_k = INFINITY;

    for (double k = 0; k < 2.0; k += 1e-4) {

        int i = 0;
        double square = 0;

        for (int T = 30; T < 40; T += 3) {

            double A_fin_calc = ODE_solver(A0, r, k, T_Threshold, T, dt, n);
            double A_fin_data = only_dens[i];
            square = square + (A_fin_calc - A_fin_data)*(A_fin_calc - A_fin_data);
            i++;
        }
        double RMSE_k = sqrt(square/4.0);

        // Export the error for each tested k:
        fprintf(error_file, "%s,%s,%.6f,%.6f\n", site, species, k, RMSE_k);

        if (RMSE_k < RMSE_best_k) {
            RMSE_best_k = RMSE_k;
            best_k = k;
        }
    
    }

    return best_k;
}