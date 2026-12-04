#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"

double critical_T(double * only_temp, int nb_years) {
    for (int n = 0; n < nb_years; n++) {
        for (int m = 0; m < 12; m++) {
            double sum_month = sum_month + only_temp[12 * n + m];

        }
    }
// pourquoi il reconnait pas sum_jan...? c'est parce que je l'ai pas return de mon for?
//   double max_tot_mean = sum_jan / nb_years;


}
//créer header? (.h)