// Main program for the model.

// Reads historical temperatures and measured algae densities, calculates thermal tresholds for each site, 
// calibrates the thermal sensitivity coefficients k values, and simulated algae densities using Euler's method.

// The results are exported to csv files to analyse them in Python.

#include <stdio.h>
#include <math.h>
#include "ODE_solver.h"
#include "read_file.h"
#include "critical_T.h"
#include "find_k.h"
#include "bleaching.h"

int main(void) {

// Store historical monthly or daily sea surface temperatures in arrays:
double temp_eilat[500]; 
double temp_alwajh[500];
double daily_eilat[10000];
double daily_alwajh[10000];

// Read daily sea surface temperature for Eilat and Al Wajh, from 2000 to 2018:
int n_days_eilat = read_file("data/daily_temp.csv", daily_eilat, 10000, "daily Eilat", NULL, NULL, 0.0);
int n_days_alwajh = read_file("data/daily_temp.csv", daily_alwajh, 10000, "daily Al Wajh", NULL, NULL, 0.0);

// Read monthly sea surface temperatures for both sites, from 2000 to 2018:
int length_eilat = read_file("data/data_temp.csv", temp_eilat, 500, "temperature Eilat", NULL, NULL, 0.0);
int length_alwajh = read_file("data/data_temp.csv", temp_alwajh, 500, "temperature Al Wajh", NULL, NULL, 0.0);

// Show number of temperatures in the terminal
printf("Number of Eilat temperatures: %d\n", length_eilat);
printf("Number of Al Wajh temperatures: %d\n", length_alwajh);
printf("Number of daily Eilat temperatures: %d\n", n_days_eilat);
printf("Number of daily Al Wajh temperatures: %d\n", n_days_alwajh);

if (length_eilat == 228 && length_alwajh == 228) {

    // Calculate the thermal treshold for each site, using MMM + 1: 
    double T_crit_eilat = critical_T(temp_eilat, 19);
    double T_crit_alwajh = critical_T(temp_alwajh, 19);

    printf("Critical temperature Eilat: %.2f C\n", T_crit_eilat);
    printf("Critical temperature Al Wajh: %.2f C\n", T_crit_alwajh);

    // Define sites and coral genera:
    char *sites[2] = {"Eilat", "AlWajh"};
    char *species[2] = {"Pocillopora", "Acropora"};

    // Store thermal thresholds, in the same order as the sites:
    double T_crit[2] = {T_crit_eilat, T_crit_alwajh};

    // Temperatures used in the experiments, in [°C]: 
    double temperatures[4] = {30.0, 33.0, 36.0, 39.0};

    // Simulation parameters (time in hours):
    double r = 0.05/24; 
    // Duration of the experimental heat exposure (in hours):
    double duration = 18.0; 
    // Number of time steps used in Euler's method:
    int n = 1800; 
    // Time step for the numerical integration:
    double dt = duration / n; 
    // Fraction of remaining symbionts below which the coral is considered bleached:
    double fraction_remaining = 0.2;
    // duration of our hypothetic heat exposure to find the bleaching temperature:
    double duration_bleaching = 72.0; 
    // Number of time steps:
    int n_bleaching = (int)(duration_bleaching/dt); 

    // Store the calibrated thermal sensitivity coefficient for each site and coral genus:
    FILE *file_k = fopen("results/calibrated_k.csv", "w"); 
    // Store measured and simulated algae densities:
    FILE *file_curves = fopen("results/curves.csv", "w");
    // Store the RMSE associated to each tested k value:
    FILE *file_errors = fopen("results/errors.csv", "w");
    // Store the annual warming scenarios (current, +2°C, +4°C):
    FILE *file_scenarios = fopen("results/scenarios.csv", "w");
    // Store the DHW values:
    FILE *file_dhw = fopen("results/dhw.csv", "w");

    // Check that all files have opened successfully:
    if (file_k == NULL || file_curves == NULL || file_errors == NULL) {
        printf("Error opening output files\n");

        // Close successfully opened files before exiting:
        if (file_k != NULL) fclose(file_k);
        if (file_curves != NULL) fclose(file_curves);
        if (file_errors != NULL) fclose(file_errors); 
        if (file_scenarios != NULL) fclose(file_scenarios); 
        if (file_dhw != NULL) fclose(file_scenarios); 

        return 1;
    }

    // Set the CSV files headers:
    fprintf(file_k, "Site,Species,k\n");
    fprintf(file_curves, "Site,Species,Temperature,Measured,Simulated\n");
    fprintf(file_errors, "Site,Species,k,RMSE\n");
    fprintf(file_scenarios, "Site,Species,Day,Current,Plus2,Plus4\n");
    fprintf(file_dhw, "Site,MMM,Day,Current,Plus2,Plus4\n");

    // Calibration for each site-genus combination:
    // Loop over the two sites:
    for (int s = 0; s < 2; s++) {

        // daily temperature for current site
        double *T_daily = (s == 0) ? daily_eilat : daily_alwajh;
        int n_days = (s == 0) ? n_days_eilat : n_days_alwajh;

        // calculating DHW according to our formula (84 days, 12 weeks rolling window)
        double MMM = T_crit[s] - 1.0;   // Return m^Maximum Monthly Mean of the current site
        for (int d = 0; d < n_days; d++) {
            int start = (d - 83 > 0) ? (d - 83) : 0;    // Fix first day of the 84 day window ending on day d (if the window can't be 84 day, first day is day 0) 
            double sum_curr = 0.0, sum_p2 = 0.0, sum_p4 = 0.0;

            for (int j = start; j <= d; j++) {
                if (T_daily[j] >= T_crit[s]) {      // temperature day j only counted if it was at least equal to the critical temperature
                    sum_curr += (T_daily[j] - MMM);
                }
                if (T_daily[j] + 2.0 >= T_crit[s]) {
                    sum_p2 += (T_daily[j] + 2.0 - MMM);
                }
                if (T_daily[j] + 4.0 >= T_crit[s]) {
                    sum_p4 += (T_daily[j] + 4.0 - MMM);
                }
            }
            // Convert into °C-week and CSV export:
            fprintf(file_dhw, "%s,%.2f,%d,%.6f,%.6f,%.6f\n", sites[s], MMM, d, sum_curr / 7.0, sum_p2 / 7.0, sum_p4 / 7.0);
        }

        // Loop over the two coral genera:
        for (int g = 0; g < 2; g++) { 
            double only_dens[4]; 

            // Calculate the mean density for each experimental temperature:
            for (int t = 0; t < 4; t++) { 
                double densities[500];

                // Read density measurements for the current site, species and temperature (returns the number of values recorded)
                int count = read_file("data/data_clear.csv", densities, 500, "algae density", sites[s], species[g], temperatures[t]);
                if (count <= 0) {
                    printf("Missing density data for %s - %s at %.1f C\n", sites[s], species[g], temperatures[t]);
                    
                    fclose(file_k);
                    fclose(file_curves);
                    fclose(file_errors);
                    fclose(file_scenarios);
                    fclose(file_dhw);

                    return 1;
                }
                
                // Sum the density measurements for all experimental replicates, to calculate the mean:
                double sum = 0.0;

                for (int j = 0; j < count; j++) {
                    sum += densities[j];
                }

                // Mean for each temperature:
                only_dens[t] = sum / count; 
            }

            // Use the mean experimental density at 30 °C as the reference initial density: 
            double A0 = only_dens[0];

            //use the site-specific thermal threshold 
            double T_ref = T_crit[s]; 

            // Calibrate the thermal sensitivity coefficient k, by minimizing the RMSE between measured and simulated algae densities:
            double best_k = find_k(only_dens, T_ref, r, dt, n, file_errors, sites[s], species[g]);

            printf("%s - %s: k = %.6f\n", sites[s], species[g], best_k); 

            // Export the calibrated k value for the current site and genus:
            fprintf(file_k, "%s,%s,%.6f\n", sites[s], species[g], best_k); 

            // Determine the bleaching temperature:
            double T_bleaching = bleaching(A0, r, best_k, T_crit[s], dt, n_bleaching, fraction_remaining); 

            // Calculate the temperature difference relative to the critical temperature Tcrit
            double delta_T = T_bleaching -  T_crit[s]; 

            printf("%s - %s: Bleaching temperature = %.2f C\n", sites[s], species[g], T_bleaching);
            printf("%s - %s: Temperature difference = %.2f C\n", sites[s], species[g], delta_T);

            // Simulated algae densities at each experimental temperature using the calibrated k value:
            for (int t = 0; t < 4; t++) {
                
                // Solve the ODE with Euler's method (4 simultations with the same k value but with 4 different temperatures):
                double simulated = ODE_solver(A0, r, best_k, T_ref, temperatures[t], dt, n);
                
                // Export measured and simulated densities for plotting in Python:
                fprintf(file_curves,"%s,%s,%.2f,%.6f,%.6f\n", sites[s], species[g], temperatures[t], only_dens[t], simulated);
            }

            // Annual simulation (dt = 24 hours):
            double A_curr = A0, A_p2 = A0, A_p4 = A0;
            double dt_day = 24.0;

            for (int d = 0; d < n_days; d++) {
                double stress_curr = (T_daily[d] > T_ref) ? (T_daily[d] - T_ref) : 0.0;             // Check whether T is above critical T
                double stress_p2   = (T_daily[d] + 2.0 > T_ref) ? (T_daily[d] + 2.0 - T_ref) : 0.0;
                double stress_p4   = (T_daily[d] + 4.0 > T_ref) ? (T_daily[d] + 4.0 - T_ref) : 0.0;

                A_curr += dt_day * (r * A_curr * (1.0 - A_curr / A0) - best_k * stress_curr * A_curr);  // Calculate concentration algae, same method as ODE solver but the function is not used as our dt for k and this are too different
                A_p2   += dt_day * (r * A_p2   * (1.0 - A_p2   / A0) - best_k * stress_p2   * A_p2);
                A_p4   += dt_day * (r * A_p4   * (1.0 - A_p4   / A0) - best_k * stress_p4   * A_p4);

                if (A_curr < 0.0) A_curr = 0.0;     // Keep the algae density positive
                if (A_p2   < 0.0) A_p2   = 0.0;
                if (A_p4   < 0.0) A_p4   = 0.0;

                fprintf(file_scenarios, "%s,%s,%d,%.6f,%.6f,%.6f\n", sites[s], species[g], d, A_curr, A_p2, A_p4);
            }
        }
    }

    fclose(file_k);
    fclose(file_curves);
    fclose(file_errors);
    fclose(file_scenarios);
    fclose(file_dhw);

    return 0;
} else {
    printf("Error: unexpected number of temperature records.\n");
    return 1;
}
}


    

