// Calibration of k, the thermal sensitivity coefficient.

// Tests different values of k, compares measured and simulated algae densities using the Root Mean Square Error (RMSE).
// Returns the k value that minimises the RMSE.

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
    
    // Use the mean measured algae density at 30°C as the initial reference density
    double A0 = only_dens[0];

    // Initialise the best k and the minimum RMSE with infinity so that the first calculated finite value is considered as the best.
    double best_k = 0.0;
    double RMSE_best_k = INFINITY; 

    for (double k = 0; k < 2.0; k += 1e-4) { //penser à justifier l'intervalle dans le rapport

        // For each k, reset the density index and the sum of squared errors.
        int i = 0;
        double square = 0; //év. appeler square: sum_squared_errors pour que ce soit plus clair?

        // Loop over the four experimental temperatures (30, 33, 36 and 39 °C).
        for (int T = 30; T < 40; T += 3) {

            // Calculate the final algae density, using Euleur's method.
            double A_fin_calc = ODE_solver(A0, r, k, T_Threshold, T, dt, n);

            // Use the mean measured algae density at the corresponding temperature:
            double A_fin_data = only_dens[i];
            
            // Sum the squared differences between simulated and measured densities.
            square = square + (A_fin_calc - A_fin_data)*(A_fin_calc - A_fin_data);
            i++;
        }

        double RMSE_k = sqrt(square/4.0);

        // Export the RMSE for each tested k to the CSV file:
        fprintf(error_file, "%s,%s,%.6f,%.6f\n", site, species, k, RMSE_k);

        // Update best k if a lower RMSE is found.
        if (RMSE_k < RMSE_best_k) {
            RMSE_best_k = RMSE_k;
            best_k = k;
        }
    
    }

    return best_k;
}