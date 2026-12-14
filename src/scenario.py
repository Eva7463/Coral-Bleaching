# simulation of the variation in symbiont density for future scenarios of warming, using our calculated k

from pathlib import Path
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import csv

with open("results/calibrated_k.csv", "r", encoding="utf-8-sig") as f:
    calibrated_k = list(csv.DictReader(f))      # reads the file as a dictionnary

with open("results/curves.csv", "r", encoding="utf-8-sig") as f:
    curves = list(csv.DictReader(f))

# dictionnary with the number of each month as keys
months_Al_Wajh: dict[str, list[float]] = {"01": [], "02": [], "03": [], "04": [], "05": [], "06": [], "07": [], "08": [], "09": [], "10": [], "11": [], "12": []}
months_Eilat: dict[str, list[float]] = {"01": [], "02": [], "03": [], "04": [], "05": [], "06": [], "07": [], "08": [], "09": [], "10": [], "11": [], "12": []}


with open("data/data_temp.csv", "r", encoding="utf-8-sig") as f:
    next(f)  # skips the first line (the titles)
    for line in f:
        parts = line.split()  # splits into parts and puts each element in a list
        if len(parts) != 4:   # skips incomplete lines to avoid errors
            continue

        number_month = parts[0][-2:]    # takes the last 2 characters, meaning the number of the month ("01", "02",...)
           
        months_Eilat[number_month].append(float(parts[2]))
        months_Al_Wajh[number_month].append(float(parts[3]))

# mean of each month over every year
clim_Al_Wajh = []
clim_Eilat = []

for month in months_Al_Wajh:
    mean = sum(months_Al_Wajh[month]) / len(months_Al_Wajh[month])
    clim_Al_Wajh.append(round(mean, 2))
for month in months_Eilat:
    mean = sum(months_Eilat[month]) / len(months_Eilat[month])
    clim_Eilat.append(round(mean, 2))

MMM_Eilat = max(clim_Eilat)     # we take the hottest month
MMM_Al_Wajh = max(clim_Al_Wajh)

T_crit_sites: dict[str, float] = {"Eilat": MMM_Eilat + 1, "AlWajh": MMM_Al_Wajh + 1}    # critical temperature is the Maximum Monthly Mean + 1 degree

# simulating a +2°C scenario over a whole fictional year
clim_Al_Wajh_plus2 = [temp + 2 for temp in clim_Al_Wajh]
clim_Eilat_plus2 = [temp + 2 for temp in clim_Eilat]

# growth rate of symbiont in coral
r = 0.05/24

def simulated_year(monthly_temps, A0, k, T_crit, r):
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


# Takes the list of sites and species in the order of the file
sites = []
species = []
for row in calibrated_k:
    if row["Site"] not in sites:
        sites.append(row["Site"])
    if row["Species"] not in species:
        species.append(row["Species"])

# Graph: evolution of the algae density over a year (2000-2018 mean temperatures (≈ actual) vs +2°C scenario)
fig, axes = plt.subplots(2, 2, figsize=(11, 8))

for i, site in enumerate(sites):

    for j, genus in enumerate(species):  # will be executed 4 times in total
        # Pulls best k from file and T_crit if it's there
        best_k = 0.0
        for row in calibrated_k:
            if row["Site"] == site and row["Species"] == genus:
                best_k = float(row["k"])
                if "T_crit" in row:
                    T_crit = float(row["T_crit"])

        # Pulls initial density (A0, fixed at our lowest available temperature, 30°C)
        temps_exp = []
        densites_exp = []
        for row in curves:
            if row["Site"] == site and row["Species"] == genus:
                temps_exp.append(float(row["Temperature"]))
                densites_exp.append(float(row["Measured"]))

        index_min = temps_exp.index(min(temps_exp))
        A0 = densites_exp[index_min]

        # Select the temperature curves of the right site
        T_crit_site = T_crit_sites[site]

        if site == "Eilat":
            temp_actuel = clim_Eilat
            temp_plus2 = clim_Eilat_plus2
        else:                               # so if its Al Wajh
            temp_actuel = clim_Al_Wajh
            temp_plus2 = clim_Al_Wajh_plus2

        days, dens_actuel = simulated_year(temp_actuel, A0, best_k, T_crit_site, r)
        days, dens_plus2 = simulated_year(temp_plus2, A0, best_k, T_crit_site, r)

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
# same code structure as for the other scenario
clim_Al_Wajh_plus4 = [temp + 4 for temp in clim_Al_Wajh]
clim_Eilat_plus4 = [temp + 4 for temp in clim_Eilat]

# growth rate
r = 0.05/24

sites = []
species = []
for row in calibrated_k:
    if row["Site"] not in sites:
        sites.append(row["Site"])
    if row["Species"] not in species:
        species.append(row["Species"])

# Graph: 2000-2018 mean vs future +4°C scenario
fig, axes = plt.subplots(2, 2, figsize=(11, 8))

for i, site in enumerate(sites):

    for j, genus in enumerate(species):  # en tout ça l'exécutera 4 fois

        best_k = 0.0
        for row in calibrated_k:
            if row["Site"] == site and row["Species"] == genus:
                best_k = float(row["k"])
                if "T_crit" in row:
                    T_crit = float(row["T_crit"])

        temps_exp = []
        densites_exp = []
        for row in curves:
            if row["Site"] == site and row["Species"] == genus:
                temps_exp.append(float(row["Temperature"]))
                densites_exp.append(float(row["Measured"]))

        index_min = temps_exp.index(min(temps_exp))
        A0 = densites_exp[index_min]

        if site == "Eilat":
            temp_actuel = clim_Eilat
            temp_plus4 = clim_Eilat_plus4
        else:
            temp_actuel = clim_Al_Wajh
            temp_plus4 = clim_Al_Wajh_plus4

        days, dens_actuel = simulated_year(temp_actuel, A0, best_k, T_crit_site, r)
        days, dens_plus4 = simulated_year(temp_plus4, A0, best_k, T_crit_site, r)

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
# !!!! changer T_crit, trouver comment utiliser fonction critical_T.c
# USE ODE_SOLVER