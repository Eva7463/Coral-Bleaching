// Function used to read the two types of data files:
// Historical sea surface temperatures and measured symbiont densities

#include "read_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ODE_solver.h"
#include "constants.h"

int read_file(char * fileName, double * table, int length, char *type, char *site, char *species, double temperature) {

    FILE * file = fopen(fileName, "r");

    if (file == NULL) {
        fprintf(stderr, "Error: cannot open file %s\n", fileName);
        exit(1);
    }

    int n = 0;

    char buffer[500];

    // 1 bloc of code for Eilat and one for Al Wajh
    // Read historical sea surface temperatures in Eilat
    if (strcmp(type, "temperature Eilat") == 0) {

        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {

            // Ignore the first two columns and extract the temperatures of Eilat
            if (sscanf(buffer, "%*s %*d %lf", &table[n]) == 1) { 

                n++;
            }
        }
    }

    // Read historical temperatures in Al Wajh
    if (strcmp(type, "temperature Al Wajh") == 0) {
        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {

            // Ignore the first three columns and extract the temperatures in Al Wajh
            if (sscanf(buffer, "%*s %*d %*f %lf", &table[n]) == 1) {
                n++;
            }
        }
    }

    // Read daily sea surface temperatures in Eilat (comma-separated)
    if (strcmp(type, "daily Eilat") == 0) {
        int year;
        double temp;
        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {
            if (sscanf(buffer, "%*[^,],%d,%lf", &year, &temp) == 2 && year == SIMULATION_YEAR) {
                table[n] = temp;
                n++;
            }
        }
    }

    // Read daily sea surface temperatures in Al Wajh (comma-separated)
    if (strcmp(type, "daily Al Wajh") == 0) {
        int year;
        double temp;
        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {
            if (sscanf(buffer, "%*[^,],%d,%*f,%lf", &year, &temp) == 2 && year == SIMULATION_YEAR) {
                table[n] = temp;
                n++;
            }
        }
    }

    // Read experimental measures of symbiont densities
    if (strcmp(type, "algae density") == 0) {

        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {

            char *columns[11];

            int i = 0;

            // Extract the first value, use the comma as the separator
            char *token = strtok(buffer, ",");

            while (token != NULL && i < 11) {
                columns[i] = token;
                i++;

                // Extract the next value from the same line
                token = strtok(NULL, ",");
            }

        // Check that 11 columns have been extracted
        if (i == 11) {

            // Select only the rows corresponding to the asked site, species and temperature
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
