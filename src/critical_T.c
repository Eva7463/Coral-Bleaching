#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"
#include "critical_T.h"


double critical_T(double * only_temp, int nb_years) {

    double max_tot_mean = only_temp[0]; // initialise the temperatures 

    for (int m = 0; m < 12; m++) { //iteration for each month

        double sum_month = 0.0; 

        for (int n = 0; n < nb_years; n++) { //iteration for each year (2000-2018)

            sum_month = sum_month + only_temp[12 * n + m]; //
        }

        double mean_month = sum_month / nb_years;

        if (m == 0 || mean_month > max_tot_mean) {
        max_tot_mean = mean_month; 
        }
    }

    return max_tot_mean + 1.0;
}
