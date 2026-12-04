#include <stdio.h>
#include "ODE_solver.h"
#include "read_file.h"

// tryin to see if my code works...
int main(int argc, char * argv[]) {

    double only_temp[500];
    int length = read_file("data/data_temp.csv", only_temp, 500, "temperature");

    for (int j = 0; j < length; j++) {
        printf("%.3f\n", only_temp[j]);
    }

    printf("total of %d temperatures\n", length);

    double only_dens[500];
    int len = read_file("data/data_clear.csv", only_dens, 500, "algae density");

    for (int j = 0; j < len; j++) {
        printf("%.0f\n", only_dens[j]);
    }

    printf("total of %d densities\n", len);

// problème avec length, ça me retourne la dernière valeur alors que je voudrais le nb de valeus en tout

    return 0;
}