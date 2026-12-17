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
#include "constants.h"

// Thermal stress: number of degrees above the threshold (0 if the temperature is below the threshold):
double calculate_thermal_stress(double temperature, double threshold) {
    return (temperature > threshold) ? (temperature - threshold) : 0.0;
}

int main(void) {

// Store historical monthly or daily sea surface temperatures in arrays:
double temp_eilat[MAX_MONTHLY_TEMPS]; 
double temp_alwajh[MAX_MONTHLY_TEMPS];
double daily_eilat[MAX_DAILY_TEMPS];
double daily_alwajh[MAX_DAILY_TEMPS];

// Read daily sea surface temperature for Eilat and Al Wajh, from 2000 to 2018:
int n_days_eilat = read_file(DATA_DAILY_TEMP, daily_eilat, MAX_DAILY_TEMPS, "daily Eilat", NULL, NULL, 0.0);
int n_days_alwajh = read_file(DATA_DAILY_TEMP, daily_alwajh, MAX_DAILY_TEMPS, "daily Al Wajh", NULL, NULL, 0.0);

// Read monthly sea surface temperatures for both sites, from 2000 to 2018:
int length_eilat = read_file(DATA_MONTHLY_TEMP, temp_eilat, MAX_MONTHLY_TEMPS, "temperature Eilat", NULL, NULL, 0.0);
int length_alwajh = read_file(DATA_MONTHLY_TEMP, temp_alwajh, MAX_MONTHLY_TEMPS, "temperature Al Wajh", NULL, NULL, 0.0);

// Show number of temperatures in the terminal
printf("Number of Eilat temperatures: %d\n", length_eilat);
printf("Number of Al Wajh temperatures: %d\n", length_alwajh);
printf("Number of daily Eilat temperatures: %d\n", n_days_eilat);
printf("Number of daily Al Wajh temperatures: %d\n", n_days_alwajh);

if (length_eilat == MONTHLY_TEMPS_EXPECTED && length_alwajh == MONTHLY_TEMPS_EXPECTED) {

    // Calculate the thermal treshold for each site, using MMM + 1: 
    double T_crit_eilat = critical_T(temp_eilat, NUM_YEARS);
    double T_crit_alwajh = critical_T(temp_alwajh, NUM_YEARS);

    printf("Critical temperature Eilat: %.2f C\n", T_crit_eilat);
    printf("Critical temperature Al Wajh: %.2f C\n", T_crit_alwajh);

    // Define sites and coral genera:
    char *sites[NUM_SITES] = {"Eilat", "AlWajh"};
    char *species[NUM_SPECIES] = {"Pocillopora", "Acropora"};

    // Store thermal thresholds, in the same order as the sites:
    double T_crit[NUM_SITES] = {T_crit_eilat, T_crit_alwajh};

    // Temperatures used in the experiments, in [°C]: 
    double temperatures[NUM_TEMPERATURES] = EXPERIMENT_TEMPS;

    // Simulation parameters (time in hours):
    double r = GROWTH_RATE; 
    // Duration of the experimental heat exposure (in hours):
    double duration = EXPERIMENT_DURATION; 
    // Number of time steps used in Euler's method:
    int n = EULER_STEPS; 
    // Time step for the numerical integration:
    double dt = duration / n; 
    // Fraction of remaining symbionts below which the coral is considered bleached:
    double fraction_remaining = BLEACHING_THRESHOLD;
    // duration of our hypothetic heat exposure to find the bleaching temperature:
    double duration_bleaching = BLEACHING_DURATION; 
    // Number of time steps:
    int n_bleaching = (int)(duration_bleaching/dt); 

    // Store the calibrated thermal sensitivity coefficient for each site and coral genus:
    FILE *file_k = fopen(RESULTS_K, "w"); 
    // Store measured and simulated algae densities:
    FILE *file_curves = fopen(RESULTS_CURVES, "w");
    // Store the RMSE associated to each tested k value:
    FILE *file_errors = fopen(RESULTS_ERRORS, "w");
    // Store the annual warming scenarios (current, +2°C, +4°C):
    FILE *file_scenarios = fopen(RESULTS_SCENARIOS, "w");
    // Store the DHW values:
    FILE *file_dhw = fopen(RESULTS_DHW, "w");

    // Check that all files have opened successfully:
    if (file_k == NULL || file_curves == NULL || file_errors == NULL ||
        file_scenarios == NULL || file_dhw == NULL) {
        printf("Error opening output files\n");

        // Close successfully opened files before exiting:
        if (file_k != NULL) fclose(file_k);
        if (file_curves != NULL) fclose(file_curves);
        if (file_errors != NULL) fclose(file_errors); 
        if (file_scenarios != NULL) fclose(file_scenarios); 
        if (file_dhw != NULL) fclose(file_dhw); 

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
    for (int s = 0; s < NUM_SITES; s++) {

        // daily temperature for current site
        double *T_daily = (s == 0) ? daily_eilat : daily_alwajh;
        int n_days = (s == 0) ? n_days_eilat : n_days_alwajh;

        // calculating DHW according to our formula (84 days, 12 weeks rolling window)
        double MMM = T_crit[s] - MMM_OFFSET;   // Return m^Maximum Monthly Mean of the current site
        for (int d = 0; d < n_days; d++) {
            int start = (d - DHW_WINDOW_DAYS + 1 > 0) ? (d - DHW_WINDOW_DAYS + 1) : 0;    // Fix first day of the 84 day window ending on day d (if the window can't be 84 day, first day is day 0) 
            double sum_curr = 0.0, sum_p2 = 0.0, sum_p4 = 0.0;

            for (int j = start; j <= d; j++) {
                if (T_daily[j] >= T_crit[s]) {      // temperature day j only counted if it was at least equal to the critical temperature
                    sum_curr += (T_daily[j] - MMM);
                }
                if (T_daily[j] + WARMING_PLUS2 >= T_crit[s]) {
                    sum_p2 += (T_daily[j] + WARMING_PLUS2 - MMM);
                }
                if (T_daily[j] + WARMING_PLUS4 >= T_crit[s]) {
                    sum_p4 += (T_daily[j] + WARMING_PLUS4 - MMM);
                }
            }
            // Convert into °C-week and CSV export:
            fprintf(file_dhw, "%s,%.2f,%d,%.6f,%.6f,%.6f\n", sites[s], MMM, d, sum_curr / DAYS_PER_WEEK, sum_p2 / DAYS_PER_WEEK, sum_p4 / DAYS_PER_WEEK);
        }

        // Loop over the two coral genera:
        for (int g = 0; g < NUM_SPECIES; g++) { 
            double only_dens[NUM_TEMPERATURES]; 

            // Calculate the mean density for each experimental temperature:
            for (int t = 0; t < NUM_TEMPERATURES; t++) { 
                double densities[MAX_DENSITIES];

                // Read density measurements for the current site, species and temperature (returns the number of values recorded)
                int count = read_file(DATA_DENSITIES, densities, MAX_DENSITIES, "algae density", sites[s], species[g], temperatures[t]);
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
            for (int t = 0; t < NUM_TEMPERATURES; t++) {
                
                // Solve the ODE with Euler's method (4 simultations with the same k value but with 4 different temperatures):
                double simulated = ODE_solver(A0, r, best_k, T_ref, temperatures[t], dt, n);
                
                // Export measured and simulated densities for plotting in Python:
                fprintf(file_curves,"%s,%s,%.2f,%.6f,%.6f\n", sites[s], species[g], temperatures[t], only_dens[t], simulated);
            }

            // Annual simulation (dt = 24 hours):
            double A_curr = A0, A_p2 = A0, A_p4 = A0;
            double dt_day = HOURS_PER_DAY;

            for (int d = 0; d < n_days; d++) {
                double stress_curr = calculate_thermal_stress(T_daily[d], T_ref);                  // Check whether T is above critical T
                double stress_p2   = calculate_thermal_stress(T_daily[d] + WARMING_PLUS2, T_ref);
                double stress_p4   = calculate_thermal_stress(T_daily[d] + WARMING_PLUS4, T_ref);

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