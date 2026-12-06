#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"
#include "critical_T.h"


double critical_T(double * only_temp, int nb_years) {

    double max_tot_mean = only_temp[0]; 

    for (int m = 0; m < 12; m++) {

        double sum_month = 0.0;

        for (int n = 0; n < nb_years; n++) {

            sum_month = sum_month + only_temp[12 * n + m];
        }

        double mean_month = sum_month / nb_years;

        if (m == 0 || mean_month > max_tot_mean) {
        max_tot_mean = mean_month; 
        }
    }

// pourquoi il reconnait pas sum_jan...? c'est parce que je l'ai pas return de mon for?
//   double max_tot_mean = sum_jan / nb_years;

    return max_tot_mean + 1.0;
}
//créer header? (.h)