#include "read_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "ODE_solver.h"

// taken from correction of exercise "les séismes"
int read_file(char * fileName, double * table, int length, char *type) {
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
        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) { //j'ai remplacé 100 par sizeof(buffer)
        // trouver autre moyen d'écrire cette partie si possible
            if (sscanf(buffer, "%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%lf", &table[n]) == 1) {
                n++;
            }
        }     
    }       


    fclose(file);
    return n;
}
