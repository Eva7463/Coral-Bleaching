// Function used to read the two types of data files:
// Historical sea surface temperatures and measured symbiont densities

#include "read_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TARGET_YEAR 2015    // Reference year (can be changed)

// Inspired by the solution of the "les séismes" exercise
int read_file(char * fileName, double * table, int length, char *type, char *site, char *species, double temperature) {

    // Open the file in read mode
    FILE * file = fopen(fileName, "r");

    // Check whether opening the file was successful
    if (file == NULL) {
        fprintf(stderr, "Error opening %s\n", fileName);
        exit(1);
    }

    // Initialise the number of values stored in the array
    int n = 0;

    // Buffer is used to store temporarily the lines of the file
    char buffer[500];

    // 1 block of code for Eilat and one for Al Wajh
    // Read historical sea surface temperatures in Eilat
    if (strcmp(type, "temperature Eilat") == 0) {

        // Read the file line by line, until either the end of the file or the capacity of the array is reached
        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {

            // Ignore the first two columns and extract the temperatures of Eilat
            if (sscanf(buffer, "%*s %*d %lf", &table[n]) == 1) { 

                // Increment the number of stored values 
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
            if (sscanf(buffer, "%*[^,],%d,%lf", &year, &temp) == 2 && year == TARGET_YEAR) {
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
            if (sscanf(buffer, "%*[^,],%d,%*f,%lf", &year, &temp) == 2 && year == TARGET_YEAR) {
                table[n] = temp;
                n++;
            }
        }
    }

    // Read experimental measures of symbiont densities
    if (strcmp(type, "algae density") == 0) {

        // Read the file line by line
        while (n < length && fgets(buffer, sizeof(buffer), file) != NULL) {

            // Store the 11 columns of each row
            char *columns[11];

            // Initialise the column counter
            int i = 0;

            // Extract the first value, use the comma as the separator
            char *token = strtok(buffer, ",");

            // Split the lines into its columns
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
                
                    // Convert the density into a numerical value, store it in the output array
                    table[n] = atof(columns[9]);
                    n++;
                }
            }
        }
    }

    // Close the file after reading
    fclose(file);

    // Return the total number of values stored in the array
    return n;
}
