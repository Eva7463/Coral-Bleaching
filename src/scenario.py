import csv
import matplotlib.pyplot as plt

with open("results/scenarios.csv", "r", encoding="utf-8-sig") as f:
    scenarios = list(csv.DictReader(f))

# Récupère les sites et espèces dans l'ordre du fichier CSV
sites: list[str] = []
species: list[str] = []
for row in scenarios:
    if row["Site"] not in sites:
        sites.append(row["Site"])
    if row["Species"] not in species:
        species.append(row["Species"])

# Définition des deux graphiques séparés à produire
figures_to_plot = [
    ("Plus2", "Scenario +2°C", "results/simulation_plus2.png"),
    ("Plus4", "Scenario +4°C", "results/simulation_plus4.png"),
]

for col_name, scenario_label, output_path in figures_to_plot:
    fig, axes = plt.subplots(2, 2, figsize=(11, 8))

    for i, site in enumerate(sites):
        for j, genus in enumerate(species):
            days: list[int] = []
            dens_curr: list[float] = []
            dens_scen: list[float] = []

            for row in scenarios:
                if row["Site"] == site and row["Species"] == genus:
                    days.append(int(row["Day"]))
                    dens_curr.append(float(row["Current"]))
                    dens_scen.append(float(row[col_name]))

            a0 = dens_curr[0]
            dens_curr = [100.0 * x / a0 for x in dens_curr]
            dens_scen = [100.0 * x / a0 for x in dens_scen]

            ax = axes[i, j]
            ax.plot(days, dens_curr, "-", label="Current climate")
            ax.plot(days, dens_scen, "--", label=scenario_label)

            ax.set_title(f"{site} - {genus}")
            ax.set_xlabel("Day of the year")
            ax.axhline(20.0, color="red", linestyle=":", alpha=0.7, label="Bleaching threshold (20%)")
            ax.set_ylabel("Symbiont density (% of initial)")
            ax.set_ylim(-5, 105)
            ax.legend()
            ax.grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig(output_path, dpi=300)
    plt.show()

# 2. Graphique 2 : Densité de symbiotes sur 365 jours (les 3 scénarios réunis)
fig, axes = plt.subplots(2, 2, figsize=(11, 8))

for i, site in enumerate(sites):
    for j, genus in enumerate(species):
        days_s: list[int] = []
        dens_curr_s: list[float] = []
        dens_p2: list[float] = []
        dens_p4: list[float] = []
        for row in scenarios:
            if row["Site"] == site and row["Species"] == genus:
                days_s.append(int(row["Day"]))
                dens_curr_s.append(float(row["Current"]))
                dens_p2.append(float(row["Plus2"]))
                dens_p4.append(float(row["Plus4"]))

        a0 = dens_curr_s[0]
        dens_curr_s = [100.0 * x / a0 for x in dens_curr_s]
        dens_p2 = [100.0 * x / a0 for x in dens_p2]
        dens_p4 = [100.0 * x / a0 for x in dens_p4]

        ax = axes[i, j]
        ax.plot(days_s, dens_curr, "-", label="Current climate")
        ax.plot(days_s, dens_p2, "--", label="Scenario +2°C")
        ax.plot(days_s, dens_p4, ":", label="Scenario +4°C")

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Day of the year")
        ax.set_ylabel("Symbiont density (% of initial)")
        ax.set_ylim(-5, 105)
        ax.axhline(20.0, color="red", linestyle="-.", alpha=0.7, label="Bleaching threshold (20%)")
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/simulation_scenarios.png", dpi=300)
plt.show()

# aussi intéressant de modéliser l'année la plus chaude de nos données?
# changer unités graph pour que ça soit cohérent
# !!!! changer T_crit, trouver comment utiliser fonction critical_T.c
# USE ODE_SOLVER