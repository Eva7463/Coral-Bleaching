# formula from NOAA coral reef watch
# DHW = sum over i of (hotspot(i)/7)
# where hotspot(t) = T(t) - MMM but only counted if T(t) > T_crit

from pathlib import Path
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import csv

with open("results/curves.csv", "r", encoding="utf-8-sig") as f:
    curves = list(csv.DictReader(f))

with open("results/calibrated_k.csv", "r", encoding="utf-8-sig") as f:
    calibrated_k = list(csv.DictReader(f))      # lit le fichier en mode dictionnaire

# our k is per hour and per °C so we need to find the k per day and per °C
best_ks: list[float] = []
for row in calibrated_k:
    best_ks.append(float(row["k"]))    
best_ks_day = [24 * k for k in best_ks]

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

clim_Eilat = [sum(m) / len(m) for m in months_Eilat.values()]
clim_Al_Wajh = [sum(m) / len(m) for m in months_Al_Wajh.values()]

MMM_Eilat = max(clim_Eilat)
MMM_Al_Wajh = max(clim_Al_Wajh)

# Températures journalières sur 365 jours
# doit encore mettre les bons fichiers! (avec par jour plutot que moyenne de chaque mois)
days = np.arange(365)
month_days = np.linspace(0, 364, 12)

daily_Eilat: list[float] = [float(x) for x in np.interp(days, month_days, clim_Eilat)]     # interp to "assume" the values and complete the months
daily_Al_Wajh: list[float] = [float(x) for x in np.interp(days, month_days, clim_Al_Wajh)]

# scénarios
daily_Al_Wajh_plus2 = [temp + 2 for temp in daily_Al_Wajh]
daily_Eilat_plus2 = [temp + 2 for temp in daily_Eilat]
daily_Al_Wajh_plus4 = [temp + 4 for temp in daily_Al_Wajh]
daily_Eilat_plus4 = [temp + 4 for temp in daily_Eilat]

# T is a list
def DHW(MMM: float, T_daily: list[float]) -> list[float]:
    T_crit = MMM + 1.0

    dhw_list: list[float] = []

    for i in range(len(T_daily)):
        start = max(0, i - 83)      # fenêtre glissante des 12 dernières semaines (84 jours)
        total_hotspot = 0.0

        for j in range(start, i + 1):
            if T_daily[j] >= T_crit:
                hotspot = T_daily[j] - MMM
                total_hotspot += hotspot

        dhw_list.append(total_hotspot / 7.0)

    return dhw_list

# utile de mettre ces 2 fonctions ou mieux de mettre direct dans le code?
# faire le DHW que sur une année chaude dont on a les températures je pense
# importer valeurs de températures par jour si possible

def simulate_year(T_daily: list[float], A0: float, k_day: float, T_crit: float, r: float = 0.05) -> list[float]:
    A = A0
    density: list[float] = []

    for i in range(len(T_daily)):       # dt = 1 jour
        stress = max(0.0, T_daily[i] - T_crit)
        dA = r * A * (1.0 - A / A0) - k_day * stress * A
        A = max(0.0, A + dA)
        density.append(A)
    return density


# 6. Graphique 1 : Évolution du DHW sur l'année (Eilat vs Al Wajh)
fig, axes = plt.subplots(1, 2, figsize=(11, 4.5))

sites_data = [
    ("Eilat", MMM_Eilat, daily_Eilat, daily_Eilat_plus2, daily_Eilat_plus4),
    ("Al Wajh", MMM_Al_Wajh, daily_Al_Wajh, daily_Al_Wajh_plus2, daily_Al_Wajh_plus4)
]

for i in range(len(sites_data)):
    site_name, mmm, t_curr, t_p2, t_p4 = sites_data[i]
    ax = axes[i]

    ax.plot(days, DHW(mmm, t_curr), "-", label="Current climate")
    ax.plot(days, DHW(mmm, t_p2), "--", label="Scenario +2°C")
    ax.plot(days, DHW(mmm, t_p4), ":", label="Scenario +4°C")

    # Seuils d'alerte NOAA (4 = risque de blanchissement, 8 = mortalité sévère)
    ax.axhline(4.0, color="orange", linestyle="-.", alpha=0.7, label="DHW = 4 (Bleaching)")
    ax.axhline(8.0, color="red", linestyle="-.", alpha=0.7, label="DHW = 8 (Mortality)")

    ax.set_title(f"{site_name} (MMM = {mmm:.2f}°C)")
    ax.set_xlabel("Day of the year")
    ax.set_ylabel("DHW (°C-weeks)")
    ax.legend()
    ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/dhw_scenarios.png", dpi=300)
plt.show()


# 7. Graphique 2 : Densité de symbiotes sur 365 jours (grille 2x2 comme tes autres plots)
sites: list[str] = []
species: list[str] = []
for row in calibrated_k:
    if row["Site"] not in sites:
        sites.append(row["Site"])
    if row["Species"] not in species:
        species.append(row["Species"])

T_crit_model = 30.0  # même seuil que lors de la calibration de k en C
r = 0.05             # taux de régénération naturelle des algues (jour^-1)

fig, axes = plt.subplots(2, 2, figsize=(11, 8))

for i, site in enumerate(sites):

    for j, genus in enumerate(species):

        # Récupère best_k (en h^-1 °C^-1) et le convertit en jour^-1 °C^-1 (* 24)
        best_k_hour = 0.0
        for row in calibrated_k:
            if row["Site"] == site and row["Species"] == genus:
                best_k_hour = float(row["k"])

        best_k_day = 24.0 * best_k_hour

        # Récupère la densité initiale saine A0 (au palier témoin 30°C)
        temps_exp: list[float] = []
        densites_exp: list[float] = []
        for row in curves:
            if row["Site"] == site and row["Species"] == genus:
                temps_exp.append(float(row["Temperature"]))
                densites_exp.append(float(row["Measured"]))

        index_min = temps_exp.index(min(temps_exp))
        A0 = densites_exp[index_min]

        # Sélectionne les courbes journalières du bon site
        if site == "Eilat":
            t_curr, t_p2, t_p4 = daily_Eilat, daily_Eilat_plus2, daily_Eilat_plus4
        else:
            t_curr, t_p2, t_p4 = daily_Al_Wajh, daily_Al_Wajh_plus2, daily_Al_Wajh_plus4

        dens_curr = simulate_year(t_curr, A0, best_k_day, T_crit=T_crit_model, r=r)
        dens_p2 = simulate_year(t_p2, A0, best_k_day, T_crit=T_crit_model, r=r)
        dens_p4 = simulate_year(t_p4, A0, best_k_day, T_crit=T_crit_model, r=r)

        ax = axes[i, j]

        ax.plot(days, dens_curr, "-", label="Current climate")
        ax.plot(days, dens_p2, "--", label="Scenario +2°C")
        ax.plot(days, dens_p4, ":", label="Scenario +4°C")

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Day of the year")
        ax.set_ylabel("Symbiont density")
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/simulation_scenarios.png", dpi=300)
plt.show()