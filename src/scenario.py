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

            ax = axes[i, j]
            ax.plot(days, dens_curr, "-", label="Current climate")
            ax.plot(days, dens_scen, "--", label=scenario_label)

            ax.set_title(f"{site} - {genus}")
            ax.set_xlabel("Day of the year")
            ax.set_ylabel("Symbiont density")
            ax.legend()
            ax.grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig(output_path, dpi=300)
    plt.show()

# aussi intéressant de modéliser l'année la plus chaude de nos données?
# changer unités graph pour que ça soit cohérent
# !!!! changer T_crit, trouver comment utiliser fonction critical_T.c
# USE ODE_SOLVER