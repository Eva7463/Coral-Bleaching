// Calculation of the critical temperature: the thermal treshold above which, according to our model, thermal stress begins to cause symbiont loss.

// Historical sea surface temperatures in Eilat and Al Wajh from 2000 to 2018 are used to determine the Maximum Monthly Mean (MMM) for each site. 
// The critical temperature is defined as Tcrit = MMM + 1°C.

#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"
#include "critical_T.h"
#include "constants.h"


double critical_T(double * temp_site, int nb_years) {

    // Initialise the MMM with the first temperature value
    double max_tot_mean = temp_site[0]; 

    for (int m = 0; m < MONTHS_PER_YEAR; m++) { 

        double sum_month = 0.0; 

        for (int n = 0; n < nb_years; n++) { 

            // Add the temperature of the current month m across all years
            sum_month = sum_month + temp_site[MONTHS_PER_YEAR * n + m]; 
        }

        double mean_month = sum_month / nb_years;

        // Update the MMM if the mean of the current month found is higher, or initialise it with the mean of the first month
        if (m == 0 || mean_month > max_tot_mean) {
        max_tot_mean = mean_month; 
        }
    }


    // Return the thermal threshold : Tcrit = MMM + 1°C
    return max_tot_mean + MMM_OFFSET;
}
