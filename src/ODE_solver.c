// A0 = value of symbiont density in a healthy host
// r = annual growth rate of zooxhantellae
// k = heat sensibility coefficient
// T_threshold = temperature threshold at which corals start to bleach (MMM + 1°C)
// T_table = table of temperature values over time
// dt = time step for numerical integration => besoin ou direct dans fonction?

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double ODE_solver(double A0, double r, double k, double T_threshold, double *T_table[], double dt) {
    double A = A0; // Initialize symbiont density => utile??
    int n = sizeof(T_table) / sizeof(T_table[0][4]); // Number of time steps => pourquoi la division par sizeof(T_table[0])?

    // extract from our data a vector containing only the temperatures (without dates, coordinates,...)
    double *only_temp;
    for (int t = 0; t < n; t++) {
        only_temp[t] = T_table[t][4];
    } 

    for (int i = 0; i < n; i++) {
        double T = only_temp[i]; // Current temperature
        double dA_dt;

        if (T > T_threshold) {
            dA_dt = r * A - k * (T - T_threshold) * A; // Growth and bleaching effect
        } else {
            dA_dt = r * A; // Only growth effect
        }

        A += dA_dt * dt; // Update symbiont density using Euler's method => pas capté
    }

    return A; // Return final symbiont density after simulation
}

// taken from correction of exercise "les séismes"
int readFile(char * fileName, double * table, int length) {
    FILE * file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "erreur\n");
        exit(1);
    }
    int n = 0;
    char buffer[500];
    while (fgets(buffer, 100, file) != NULL) {
    // trouver autre moyen d'écrire cette partie si possible
        if (sscanf(buffer, "%*[^,],%*[^,],%*[^,],%*[^,],%lf", &table[n]) == 1) {
            n++;
        }
    }

    fclose(file);
    return n;
}

// tryin to see if my code works...
int main(int argc, char * argv[]) {

    double only_temp[500];
    int length = readFile("data/data_temp.csv", only_temp, 500);

    for (int j = 0; j < length; j++) {
        printf("%f\n", only_temp[j]);
    }

    printf("total of %f temperatures\n", length);
// problème avec length, ça me retourne la dernière valeur alors que je voudrais le nb de valeus en tout

    return 0;
}
// what is the purpose of the ODE_solver function? The purpose of the ODE_solver function is to simulate the dynamics of symbiont density (A) in a coral host over time, taking into account the effects of temperature on growth and bleaching
// how do we know this is the equation? The equation used in the ODE_solver function is derived from a mathematical model that describes the growth and decline of symbiont density in response to environmental conditions, specifically temperature. The growth term (r * A) represents the natural growth of the symbionts, while the bleaching effect term (- k * (T - T_threshold) * A) accounts for the negative impact of temperatures above a certain threshold (T_threshold) on symbiont density.
// test de commit 