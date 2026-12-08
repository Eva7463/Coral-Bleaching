#include "read_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h> //je crois qu'on pourra l'enlever
#include <string.h>
#include "ODE_solver.h" //pareil

// taken from correction of exercise "les séismes"
int read_file(char * fileName, double * table, int length, char *type, char *site, char *species, double temperature) {
    FILE * file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "erreur\n");
        exit(1);
    }
    int n = 0;
    char buffer[500];

// rechercher strcmp(...)
// j'ai juste remplacé  cette partie par 2 blocs pour distinguer eilat et al wajh
    if (strcmp(type, "temperature Eilat") == 0) {
    while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {
        if (sscanf(buffer, "%*s %*d %lf", &table[n]) == 1) { // on ignore les 2 premières colonnes
            n++;
        }
    }
}

    if (strcmp(type, "temperature Al Wajh") == 0) {
        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {
            if (sscanf(buffer, "%*s %*d %*f %lf", &table[n]) == 1) {  // on ignore les 3 premières colonnes
                n++;
        }
    }
}

// pourquoi rajouter n < length
// rechercher strtok(buffer, ",") pour éviter les 4000 répétitions de %*...
    
if (strcmp(type, "algae density") == 0) {

    while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {

        char *columns[11];
        int i = 0;

        char *token = strtok(buffer, ",");

        while (token != NULL && i < 11) {
            columns[i] = token;
            i++;
            token = strtok(NULL, ",");
        }

        if (i == 11) {
            if (strcmp(columns[3], site) == 0 &&
                strcmp(columns[5], species) == 0 &&
                atof(columns[4]) == temperature) {

                table[n] = atof(columns[9]);
                n++;
            }
        }
    }
}

    fclose(file);
    return n;
}
