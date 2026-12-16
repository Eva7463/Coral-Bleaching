# formula from NOAA coral reef watch
# DHW = sum over i of (hotspot(i)/7)
# where hotspot(t) = T(t) - MMM but only counted if T(t) > T_crit

import csv
import matplotlib.pyplot as plt

with open("results/dhw.csv", "r", encoding="utf-8-sig") as f:
    dhw_data = list(csv.DictReader(f))

with open("results/scenarios.csv", "r", encoding="utf-8-sig") as f:
    scenarios = list(csv.DictReader(f))

# 1. Graphique 1 : Évolution du DHW sur l'année (Eilat vs AlWajh)
sites: list[str] = []
for row in dhw_data:
    if row["Site"] not in sites:
        sites.append(row["Site"])

fig, axes = plt.subplots(1, 2, figsize=(11, 4.5))

for i, site_name in enumerate(sites):
    days: list[int] = []
    dhw_curr: list[float] = []
    dhw_p2: list[float] = []
    dhw_p4: list[float] = []
    mmm = 0.0

    for row in dhw_data:
        if row["Site"] == site_name:
            mmm = float(row["MMM"])
            days.append(int(row["Day"]))
            dhw_curr.append(float(row["Current"]))
            dhw_p2.append(float(row["Plus2"]))
            dhw_p4.append(float(row["Plus4"]))

    ax = axes[i]
    ax.plot(days, dhw_curr, "-", label="Current climate")
    ax.plot(days, dhw_p2, "--", label="Scenario +2°C")
    ax.plot(days, dhw_p4, ":", label="Scenario +4°C")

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


# 2. Graphique 2 : Densité de symbiotes sur 365 jours (les 3 scénarios réunis)
species: list[str] = []
for row in scenarios:
    if row["Species"] not in species:
        species.append(row["Species"])

fig, axes = plt.subplots(2, 2, figsize=(11, 8))

for i, site in enumerate(sites):
    for j, genus in enumerate(species):
        days_s: list[int] = []
        dens_curr: list[float] = []
        dens_p2: list[float] = []
        dens_p4: list[float] = []

        for row in scenarios:
            if row["Site"] == site and row["Species"] == genus:
                days_s.append(int(row["Day"]))
                dens_curr.append(float(row["Current"]))
                dens_p2.append(float(row["Plus2"]))
                dens_p4.append(float(row["Plus4"]))

        ax = axes[i, j]
        ax.plot(days_s, dens_curr, "-", label="Current climate")
        ax.plot(days_s, dens_p2, "--", label="Scenario +2°C")
        ax.plot(days_s, dens_p4, ":", label="Scenario +4°C")

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Day of the year")
        ax.set_ylabel(r"Symbiont density ($\mathrm{cells/cm^2}$)")
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/simulation_scenarios.png", dpi=300)
plt.show()