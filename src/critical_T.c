#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"

double critical_T(double * only_temp, int nb_years) {
    for (int n = 0; n < nb_years; n++) {
        int n_jan = n;
        double sum_jan = sum_jan + only_temp[n_jan];

        int n_feb = n + 1;
        double sum_feb = sum_feb + only_temp[n_feb];
        
        int n_mar = n + 2;
        double sum_mar = sum_mar + only_temp[n_mar];
        
        int n_apr = n + 3;
        double sum_apr = sum_apr + only_temp[n_apr];
        
        int n_may = n + 4;
        double sum_may = sum_may + only_temp[n_may];
        
        int n_jun = n + 5;
        double sum_jun = sum_jun + only_temp[n_jun];
        
        int n_jul = n + 6;
        double sum_jul = sum_jul + only_temp[n_jul];
        
        int n_aug = n + 7;
        double sum_aug = sum_aug + only_temp[n_aug];
        
        int n_sep = n + 8;
        double sum_sep = sum_sep + only_temp[n_sep];
        
        int n_oct = n + 9;
        double sum_oct = sum_oct + only_temp[n_oct];
        
        int n_nov = n + 10;
        double sum_nov = sum_nov + only_temp[n_nov];
        
        int n_dec = n + 11;
        double sum_dec = sum_dec + only_temp[n_dec];

    // problème jsp comment return les 12 sommes ni si j'ai besoin de le faire...    
    }
// pourquoi il reconnait pas sum_jan...? c'est parce que je l'ai pas return de mon for?
//    double max_tot_mean = sum_jan / n;

}
//créer header? (.h)