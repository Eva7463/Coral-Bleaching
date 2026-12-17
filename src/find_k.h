#ifndef FIND_K_H
#define FIND_K_H

#include <stdio.h> 

double find_k(double *only_dens, double *temperatures, double T_Threshold, double r, double dt, int n, FILE *error_file, char *site, char *species); // vérifier error_file, site pour savoir à quel site correspond les erreurs

#endif  