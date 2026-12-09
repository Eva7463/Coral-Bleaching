#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"
#include "critical_T.h"

// tryin to see if my code works...
int main(int argc, char * argv[]) {

double temp_eilat[500];
double temp_alwajh[500];

int length_eilat = read_file("data/data_temp.csv", temp_eilat, 500, "temperature Eilat", NULL, NULL, 0.0);

int length_alwajh = read_file("data/data_temp.csv", temp_alwajh, 500, "temperature Al Wajh", NULL, NULL, 0.0);

printf("Number of Eilat temperatures: %d\n", length_eilat);
printf("Number of Al Wajh temperatures: %d\n", length_alwajh);

if (length_eilat == 228 && length_alwajh == 228) {

    double T_crit_eilat = critical_T(temp_eilat, 19);
    double T_crit_alwajh = critical_T(temp_alwajh, 19);

    printf("Critical temperature Eilat: %.2f C\n", T_crit_eilat);
    printf("Critical temperature Al : %.2f C\n", T_crit_alwajh);
}

// problème avec length, ça me retourne la dernière valeur alors que je voudrais le nb de valeus en tout

    double dens_eilat_poc[500];
    double dens_eilat_acr[500];
    double dens_alwajh_poc[500];
    double dens_alwajh_acr[500];

    int n_ep = read_file("data/data_clear.csv",
        dens_eilat_poc, 500, "algae density", "Eilat", "Pocillopora", 30.0);

    int n_ea = read_file("data/data_clear.csv",
        dens_eilat_acr, 500, "algae density", "Eilat", "Acropora", 30.0);

    int n_wp = read_file("data/data_clear.csv",
        dens_alwajh_poc, 500, "algae density", "AlWajh", "Pocillopora", 30.0);

    int n_wa = read_file("data/data_clear.csv",
        dens_alwajh_acr, 500, "algae density", "AlWajh", "Acropora", 30.0);

    printf("Eilat Pocillopora: %d\n", n_ep);
    printf("Eilat Acropora: %d\n", n_ea);
    printf("Al Wajh Pocillopora: %d\n", n_wp);
    printf("Al Wajh Acropora: %d\n", n_wa);

    return 0;
}


// TO DO !!
// loop after read file so that in only_dens you only have one mean value for each temperature (mean of the 6 or 7 density values) 