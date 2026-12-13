from pathlib import Path
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import csv

with open("results/calibrated_k.csv", "r", encoding="utf-8-sig") as f:
    calibrated_k = list(csv.DictReader(f))      # lit le fichier en mode dictionnaire

with open("results/curves.csv", "r", encoding="utf-8-sig") as f:
    curves = list(csv.DictReader(f))

months_Al_Wajh: dict[str, list[float]] = {"01": [], "02": [], "03": [], "04": [], "05": [], "06": [], "07": [], "08": [], "09": [], "10": [], "11": [], "12": []}
months_Eilat: dict[str, list[float]] = {"01": [], "02": [], "03": [], "04": [], "05": [], "06": [], "07": [], "08": [], "09": [], "10": [], "11": [], "12": []}


with open("data/data_temp.csv", "r", encoding="utf-8-sig") as f:
    next(f)  # saute la première ligne (les titres dcp)
    for line in f:
        parts = line.split()  # découpe en morceaux et range dans une liste chaque élement
        if len(parts) != 4:   # saute les lignes incomplètes pour éviter les erreurs
            continue

        number_month = parts[0][-2:]          # prend les 2 derniers caractères, donc le numéro du mois
           
        months_Eilat[number_month].append(float(parts[2]))
        months_Al_Wajh[number_month].append(float(parts[3]))

# Moyenne de chaque mois sur toutes les années complètes
clim_Al_Wajh = []
clim_Eilat = []

for month in months_Al_Wajh:
    mean = sum(months_Al_Wajh[month]) / len(months_Al_Wajh[month])
    clim_Al_Wajh.append(round(mean, 2))
for month in months_Eilat:
    mean = sum(months_Eilat[month]) / len(months_Eilat[month])
    clim_Eilat.append(round(mean, 2))

# Vérification
print("Eilat   (12 mois) :", clim_Eilat)
print("Al Wajh (12 mois) :", clim_Al_Wajh)

# simulating a +2°C scenario over a whole fictional year
clim_Al_Wajh_plus2 = [temp + 2 for temp in clim_Al_Wajh]
clim_Eilat_plus2 = [temp + 2 for temp in clim_Eilat]

# Paramètres biologiques du modèle annuel
T_crit = 30.0  # température seuil (°C)
r = 0.05       # taux de régénération des algues quand T < T_crit

def simulated_year(monthly_temps, A0, k, T_crit = 30.0, r = 0.05):
    days = np.arange(365)
    month_days = np.linspace(0, 364, 12)
    daily_temps = np.interp(days, month_days, monthly_temps)

    A = A0
    density = []

    for T in daily_temps:
        stress = max(0.0, T - T_crit)
        dA = r * A * (1.0 - A / A0) - k * stress * A
        A = max(0.0, A + dA)
        density.append(A)

    return days, np.array(density)


# Récupère la liste des sites et des espèces dans l'ordre du fichier
sites = []
species = []
for row in calibrated_k:
    if row["Site"] not in sites:
        sites.append(row["Site"])
    if row["Species"] not in species:
        species.append(row["Species"])

# Graphique : évolution de la densité d'algues sur 1 an (Actuel vs +2°C)
fig, axes = plt.subplots(2, 2, figsize=(11, 8))

for i, site in enumerate(sites):

    for j, genus in enumerate(species):  # en tout ça l'exécutera 4 fois

        # Récupérer le meilleur k (et T_crit s'il est dans le fichier)
        best_k = 0.0
        for row in calibrated_k:
            if row["Site"] == site and row["Species"] == genus:
                best_k = float(row["k"])
                if "T_crit" in row:
                    T_crit = float(row["T_crit"])

        # Récupérer la densité initiale A0 (à la température la plus basse, 30°C)
        temps_exp = []
        densites_exp = []
        for row in curves:
            if row["Site"] == site and row["Species"] == genus:
                temps_exp.append(float(row["Temperature"]))
                densites_exp.append(float(row["Measured"]))

        index_min = temps_exp.index(min(temps_exp))
        A0 = densites_exp[index_min]

        # Sélectionner les courbes de température du bon site
        if site == "Eilat":
            temp_actuel = clim_Eilat
            temp_plus2 = clim_Eilat_plus2
        else:
            temp_actuel = clim_Al_Wajh
            temp_plus2 = clim_Al_Wajh_plus2

        # Lancer les deux simulations sur 365 jours
        days, dens_actuel = simulated_year(temp_actuel, A0, best_k, T_crit=T_crit, r=r)
        days, dens_plus2 = simulated_year(temp_plus2, A0, best_k, T_crit=T_crit, r=r)

        # Tracer exactement comme les 2 premiers graphiques
        ax = axes[i, j]

        ax.plot(days, dens_actuel, "-", label="Current climate")
        ax.plot(days, dens_plus2, "--", label="Scenario +2°C")

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Day of the year")
        ax.set_ylabel("Symbiont density")
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/simulation_plus2.png", dpi=300)
plt.show()

#####################################

# simulating a +4°C scenario over a whole fictional year (maybe take another temperature?)
clim_Al_Wajh_plus4 = [temp + 4 for temp in clim_Al_Wajh]
clim_Eilat_plus4 = [temp + 4 for temp in clim_Eilat]

# Paramètres biologiques du modèle annuel
T_crit = 30.0  # température seuil (°C)
r = 0.05       # taux de régénération des algues quand T < T_crit

def simulated_year(monthly_temps, A0, k, T_crit = 30.0, r = 0.05):
    days = np.arange(365)
    month_days = np.linspace(0, 364, 12)
    daily_temps = np.interp(days, month_days, monthly_temps)

    A = A0
    density = []

    for T in daily_temps:
        stress = max(0.0, T - T_crit)
        dA = r * A * (1.0 - A / A0) - k * stress * A
        A = max(0.0, A + dA)
        density.append(A)

    return days, np.array(density)


# Récupère la liste des sites et des espèces dans l'ordre du fichier
sites = []
species = []
for row in calibrated_k:
    if row["Site"] not in sites:
        sites.append(row["Site"])
    if row["Species"] not in species:
        species.append(row["Species"])

# Graphique : évolution de la densité d'algues sur 1 an (Actuel vs +2°C)
fig, axes = plt.subplots(2, 2, figsize=(11, 8))

for i, site in enumerate(sites):

    for j, genus in enumerate(species):  # en tout ça l'exécutera 4 fois

        # Récupérer le meilleur k (et T_crit s'il est dans le fichier)
        best_k = 0.0
        for row in calibrated_k:
            if row["Site"] == site and row["Species"] == genus:
                best_k = float(row["k"])
                if "T_crit" in row:
                    T_crit = float(row["T_crit"])

        # Récupérer la densité initiale A0 (à la température la plus basse, 30°C)
        temps_exp = []
        densites_exp = []
        for row in curves:
            if row["Site"] == site and row["Species"] == genus:
                temps_exp.append(float(row["Temperature"]))
                densites_exp.append(float(row["Measured"]))

        index_min = temps_exp.index(min(temps_exp))
        A0 = densites_exp[index_min]

        # Sélectionner les courbes de température du bon site
        if site == "Eilat":
            temp_actuel = clim_Eilat
            temp_plus4 = clim_Eilat_plus4
        else:
            temp_actuel = clim_Al_Wajh
            temp_plus4 = clim_Al_Wajh_plus4

        # Lancer les deux simulations sur 365 jours
        days, dens_actuel = simulated_year(temp_actuel, A0, best_k, T_crit=T_crit, r=r)
        days, dens_plus4 = simulated_year(temp_plus4, A0, best_k, T_crit=T_crit, r=r)

        # Tracer exactement comme les 2 premiers graphiques
        ax = axes[i, j]

        ax.plot(days, dens_actuel, "-", label="Current climate")
        ax.plot(days, dens_plus4, "--", label="Scenario +4°C")

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Day of the year")
        ax.set_ylabel("Symbiont density")
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/simulation_plus4.png", dpi=300)
plt.show()

# aussi intéressant de modéliser l'année la plus chaude de nos données?
# changer unités graph pour que ça soit cohérent