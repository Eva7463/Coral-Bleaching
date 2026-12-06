#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"
#include "critical_T.h"

// tryin to see if my code works...
int main(int argc, char * argv[]) {

double temp_eilat[500];
double temp_alwajh[500];

int length_eilat = read_file("data/data_temp.csv", temp_eilat, 500, "temperature Eilat");

int length_alwajh = read_file("data/data_temp.csv", temp_alwajh, 500, "temperature Al Wajh");

printf("Number of Eilat temperatures: %d\n", length_eilat);
printf("Number of Al Wajh temperatures: %d\n", length_alwajh);

if (length_eilat == 228 && length_alwajh == 228) {

    double T_crit_eilat = critical_T(temp_eilat, 19);
    double T_crit_alwajh = critical_T(temp_alwajh, 19);

    printf("Critical temperature Eilat: %.2f C\n", T_crit_eilat);
    printf("Critical temperature Al Wajh: %.2f C\n", T_crit_alwajh);
}

    double only_dens[500];
    int len = read_file("data/data_clear.csv", only_dens, 500, "algae density");

    for (int j = 0; j < len; j++) {
        printf("%.0f\n", only_dens[j]);
    }

    printf("total of %d densities\n", len);

// problème avec length, ça me retourne la dernière valeur alors que je voudrais le nb de valeus en tout

    return 0;
}