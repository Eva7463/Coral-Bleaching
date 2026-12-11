#include <stdio.h>
#include <math.h>
#include "ODE_solver.h"
#include "read_file.h"
#include "critical_T.h"
#include "find_k.h"

// tryin to see if my code works...
int main(int argc, char * argv[]) {

double temp_eilat[500];
double temp_alwajh[500];

int length_eilat = read_file("data/data_temp.csv", temp_eilat, 500, "temperature Eilat", NULL, NULL, 0.0);

int length_alwajh = read_file("data/data_temp.csv", temp_alwajh, 500, "temperature Al Wajh", NULL, NULL, 0.0);

printf("Number of Eilat temperatures: %d\n", length_eilat);
printf("Number of Al Wajh temperatures: %d\n", length_alwajh);

// ajouter si les températures sont pas les bonnes ?

if (length_eilat == 228 && length_alwajh == 228) {

    double T_crit_eilat = critical_T(temp_eilat, 19);
    double T_crit_alwajh = critical_T(temp_alwajh, 19);

    printf("Critical temperature Eilat: %.2f C\n", T_crit_eilat);
    printf("Critical temperature Al : %.2f C\n", T_crit_alwajh);


// problème avec length, ça me retourne la dernière valeur alors que je voudrais le nb de valeus en tout
    // Sites and coral genera
    char *sites[2] = {"Eilat", "AlWajh"};
    char *species[2] = {"Pocillopora", "Acropora"}; //crée 2 tableaux pour faire des boucles for

    double T_crit[2] = {T_crit_eilat, T_crit_alwajh};

    double temperatures[4] = {30.0, 33.0, 36.0, 39.0};

    // Provisional simulation parameters (hours)
    double r = 0.0; // taux de croissance des algues (négligeable pdt expérience si courte?)
    double duration = 18.0; //hours
    int n = 1800; //nombre d'itérations de la méthode d'Euler, 1800 petits intervalles
    double dt = duration / n; //petit intervalle de temps

    FILE *file_k = fopen("results/calibrated_k.csv", "w"); //w car on souhaite écrire dans ce fichier
    FILE *file_curves = fopen("results/curves.csv", "w");
    FILE *file_errors = fopen("results/errors.csv", "w");

    //calibrated_k.csv : enregistre les 4 meilleurs k pour comparer la sensibilité thermique des coraux
    //curves.csv: enregistre les densités mesurées et simulées. pour graphiques de comparaison du modèle et des données
    //errors.csv: enregistre toutes les valeurs de k testées et leurs RMSE. pour graphiques de l'erreur en fonction de k
    if (file_k == NULL || file_curves == NULL ||
        file_errors == NULL) {

        printf("Error opening output files\n");

        if (file_k != NULL) fclose(file_k);
        if (file_curves != NULL) fclose(file_curves);
        if (file_errors != NULL) fclose(file_errors); //précautions (à voir si on laisse?). si les 3 fichiers ont été 
        //correctement ouverts, on rentre jamais dans le bloc if. 
       
        return 1;
    }

    // CSV headers
    fprintf(file_k, "Site,Species,k\n"); //écris la 1ere ligne du fichier calibrated_k.csv (associé à file_k): Site,Species,k

    fprintf(file_curves,
        "Site,Species,Temperature,Measured,Simulated\n");

    fprintf(file_errors, "Site,Species,k,RMSE\n");

    // Loop over the two sites
    for (int s = 0; s < 2; s++) {

        // Loop over the two coral genera
        for (int g = 0; g < 2; g++) { // 4 combinaisons en tout, 2 genres par site

            double only_dens[4]; //création d'un tableau qui peut contenir 4 nombres, qui va contenir les densités moyennes mesurées pour chaque combinaison de site/genre

            // Calculate the mean density at each temperature
            for (int t = 0; t < 4; t++) { //on parcourt les 4 températures pour chaque combinaison (donc 16 températures)

                double densities[500];

                int count = read_file("data/data_clear.csv", densities, 500, "algae density", sites[s], species[g], temperatures[t]);
                // fct déjà créée dans read file (elle va retourner le nombre de valeurs qu'elle a lues donc le nombre de densités)
                if (count == 0) {
                    printf("Missing density data\n");

                    fclose(file_k);
                    fclose(file_curves);
                    fclose(file_errors);

                    return 1;
                }

                double sum = 0.0;

                for (int j = 0; j < count; j++) {
                    sum += densities[j];
                }

                only_dens[t] = sum / count; //4 moyennes de densités, une pour chaque température
                //différences: densities[500]= toutes les mesures à une temp.donnée, only_dens[4]=4 moyennes, une pour chaque temp.
            }

            // Reference density at 30 C: 
            double A0 = only_dens[0];

            // Effective threshold relative to the 30 C reference
            //double T_ref = fmax(T_crit[s], 30.0); //pour Eilat ça sera 30, pour Al wajh ça sera 31.06
            double T_ref = T_crit[s]; 
            printf("DEBUG: %s - T_ref = %.2f\n", sites[s], T_ref); 
            //permet de modéliser la perte supp. d'algues par rapport au traitement de ref

            // Find the optimal k
            double best_k = find_k(only_dens, T_ref, r, dt, n, file_errors, sites[s], species[g]);

            printf("%s - %s: k = %.6f\n", sites[s], species[g], best_k); //%s pour afficher chaine de charactère

            // Export the optimal k
            fprintf(file_k, "%s,%s,%.6f\n", sites[s], species[g], best_k); //enregistre mêmes infos dans calibrated_k.csv

            // Calculate and export simulated densities
            for (int t = 0; t < 4; t++) {

                double simulated = ODE_solver(A0, r, best_k, T_ref, temperatures[t], dt, n);
                // c'est une 2e boucle sur les températures; la 1ere servait à calculer les densités expérimentales moyennes,
                //celle la à calculer les densités simulées par notre modèle
                //car mtn qu'on connait le meilleur k, on peut l'utiliser dans l'equa diff
                //on fait 4 simulations avec le même k mais 4 temp. différentes

                fprintf(file_curves,"%s,%s,%.2f,%.6f,%.6f\n", sites[s], species[g], temperatures[t], only_dens[t], simulated); //python utilisera ce fichier pour tracer les courbes, comparer les résultats
            }
        }
    }

    fclose(file_k);
    fclose(file_curves);
    fclose(file_errors);

    return 0;
}
// les 3 fichiers dans results n'ont pas été créés manuellement ils ont été créés grâce à ce code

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