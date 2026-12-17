// Calibration of k, the thermal sensitivity coefficient.

// Tests different values of k, compares measured and simulated algae densities using the Root Mean Square Error (RMSE).
// Returns the k value that minimises the RMSE.

#include <stdio.h>
#include "ODE_solver.h"
#include <math.h>
#include "find_k.h"
#include "constants.h"

double find_k(double *only_dens, double *temperatures, double T_Threshold, double r, double dt, int n, FILE *error_file, char *site, char *species) {
    // Use the mean measured algae density at 30°C as the initial reference density
    double A0 = only_dens[0];

    // Initialise the best k and the minimum RMSE, best RMSE with infinity so that it could be replaced by any value at first
    double best_k = 0.0;
    double RMSE_best_k = INFINITY; 

    // Test K_STEPS + 1 values of k, from 0 to K_STEPS * K_STEP included.
    // The loop counter is an integer and k is calculated from it: adding K_STEP to a double at each
    // iteration would accumulate rounding errors, and the number of iterations would not be reliable.
    for (int step = 0; step <= K_STEPS; step++) {
        double k = step * K_STEP;

        // For each k, reset the sum of squared errors
        double square = 0; // the sum of squared errors

        // Loop over the four experimental temperatures (30, 33, 36 and 39 °C).
        for (int i = 0; i < NUM_TEMPERATURES; i++) {

            // Calculate the final algae density, using Euler's method
            double A_fin_calc = ODE_solver(A0, r, k, T_Threshold, temperatures[i], dt, n);

            // Use the mean measured algae density at the corresponding temperature (will be calculated in main)
            double A_fin_data = only_dens[i];
            
            // Sum the squared differences between simulated and measured densities (will be used in RMSE formula)
            square = square + (A_fin_calc - A_fin_data)*(A_fin_calc - A_fin_data);
        }

        double RMSE_k = sqrt(square/NUM_TEMPERATURES);

        // Export the RMSE for each tested k to the CSV file
        fprintf(error_file, "%s,%s,%.6f,%.6f\n", site, species, k, RMSE_k);

        // Update best k if a lower RMSE is found
        if (RMSE_k < RMSE_best_k) {
            RMSE_best_k = RMSE_k;
            best_k = k;
        }
    
    }

    return best_k;
}