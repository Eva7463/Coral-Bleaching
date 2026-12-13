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

int main(int argc, char * argv[]) { //pas juste mettre int main(void)?

// Arrays used to store historical monthly sea surface temperatures:
double temp_eilat[500]; 
double temp_alwajh[500];

// Read monthly sea surface temperatures for both sites, from 2000 to 2018:
int length_eilat = read_file("data/data_temp.csv", temp_eilat, 500, "temperature Eilat", NULL, NULL, 0.0);

int length_alwajh = read_file("data/data_temp.csv", temp_alwajh, 500, "temperature Al Wajh", NULL, NULL, 0.0);

printf("Number of Eilat temperatures: %d\n", length_eilat);
printf("Number of Al Wajh temperatures: %d\n", length_alwajh);

// ajouter si les températures sont pas les bonnes ?

if (length_eilat == 228 && length_alwajh == 228) {

    // Calculate the thermal treshold for each site, using MMM+1: 
    double T_crit_eilat = critical_T(temp_eilat, 19);
    double T_crit_alwajh = critical_T(temp_alwajh, 19);

    printf("Critical temperature Eilat: %.2f C\n", T_crit_eilat);
    printf("Critical temperature Al Wajh: %.2f C\n", T_crit_alwajh);

    // Define sites and coral genera:
    char *sites[2] = {"Eilat", "AlWajh"};
    char *species[2] = {"Pocillopora", "Acropora"}; //crée 2 tableaux pour faire des boucles for

    // Store thermal tresholds, same order as the sites:
    double T_crit[2] = {T_crit_eilat, T_crit_alwajh};

    // Temperatures used in the experiments, in [°C]: 
    double temperatures[4] = {30.0, 33.0, 36.0, 39.0};

    // Simulation parameters (time in hours):
    // Algal growth rate, assumed to be negligible because of the short experiment duration:
    double r = 0.0; 
    // Duration of the experimental heat exposure:
    double duration = 18.0; 
    // Number of time steps used in Euler's method:
    int n = 1800; 
    // Time step for the numerical integration:
    double dt = duration / n; 

    // Store the calibrated thermal sensitivity coefficient for each site and coral genus:
    FILE *file_k = fopen("results/calibrated_k.csv", "w"); 
    // Store measured and simulated algae densities:
    FILE *file_curves = fopen("results/curves.csv", "w");
    // Store the RMSE associated to each tested k value:
    FILE *file_errors = fopen("results/errors.csv", "w");

    //Check that all files are opened successfully:
    if (file_k == NULL || file_curves == NULL || file_errors == NULL) {

        printf("Error opening output files\n");

        // Close successfully opened files before exiting:
        if (file_k != NULL) fclose(file_k);
        if (file_curves != NULL) fclose(file_curves);
        if (file_errors != NULL) fclose(file_errors);  
       
        return 1;
    }

    // CSV headers
    fprintf(file_k, "Site,Species,k\n"); // Write first row of the calibrated_k.csv file(associated to file_k): Site,Species,k

    fprintf(file_curves, "Site,Species,Temperature,Measured,Simulated\n");

    fprintf(file_errors, "Site,Species,k,RMSE\n");

    // Calibration for each site-genus combination:
    // Loop over the two sites:
    for (int s = 0; s < 2; s++) {

        // Loop over the two coral genera:
        for (int g = 0; g < 2; g++) { 
            
            // Store the mean experimental density, at each temperature:
            double only_dens[4]; 

            // Calculate the mean density for each experimental temperature:
            for (int t = 0; t < 4; t++) { 
                
                // Store individual experimental measures: (space allocated for up to 500 measures)
                double densities[500];

                // Read density measurements for the current site, species and temperature (returns the number of values recorded)
                int count = read_file("data/data_clear.csv", densities, 500, "algae density", sites[s], species[g], temperatures[t]);

                if (count <= 0) {
                    printf("Missing density data for %s - %s at %.1f C\n", sites[s], species[g], temperatures[t]);

                    fclose(file_k);
                    fclose(file_curves);
                    fclose(file_errors);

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

            // Simulated algae densities at each experimental temperature using the calibrated k value:
            for (int t = 0; t < 4; t++) {
                
                // Solve the ODE with Euler's method (4 simultations with the same k value but with 4 different temperatures):
                double simulated = ODE_solver(A0, r, best_k, T_ref, temperatures[t], dt, n);
                
                // Export measured and simulated densities for plotting in Python:
                fprintf(file_curves,"%s,%s,%.2f,%.6f,%.6f\n", sites[s], species[g], temperatures[t], only_dens[t], simulated); 
            }
        }
    }

    fclose(file_k);
    fclose(file_curves);
    fclose(file_errors);

    return 0;
}

    

