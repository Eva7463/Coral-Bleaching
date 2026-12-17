# Plot the different temperature scenarios to visualize how coral bleaching looks over a year accroding to our model

import csv
import matplotlib.pyplot as plt

# Get the temperatures calculated in main.c:
with open("results/scenarios.csv", "r", encoding="utf-8-sig") as f:
    scenarios = list(csv.DictReader(f))

# Get the sites and genera in the order of the CSV file:
sites: list[str] = []
species: list[str] = []
for row in scenarios:
    if row["Site"] not in sites:
        sites.append(row["Site"])
    if row["Species"] not in species:
        species.append(row["Species"])

# The two different scenarios we want to plot:
figures_to_plot = [
    ("Plus2", "Scenario +2°C", "results/simulation_plus2.png"),
    ("Plus4", "Scenario +4°C", "results/simulation_plus4.png"),
]

# Generate one 2x2 figure per warming scenario:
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

            # Normalize to percentage to compare densiteis on the same scale
            a0 = dens_curr[0]
            dens_curr = [100.0 * x / a0 for x in dens_curr]
            dens_scen = [100.0 * x / a0 for x in dens_scen]

            ax = axes[i, j]
            ax.plot(days, dens_curr, "-", label="Current climate")
            ax.plot(days, dens_scen, "--", label=scenario_label)

            ax.set_title(f"{site} - {genus}")
            ax.set_xlabel("Day of the year")
            ax.axhline(20.0, color="red", linestyle=":", label="Bleaching threshold (20%)") # Put bleaching threshold in the graph at 20%
            ax.set_ylabel("Symbiont density (% of initial)")
            ax.set_ylim(-5, 105)    # Start before 0 and end after 100 to see the lines better
            ax.legend()
            ax.grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig(output_path, dpi=300)
    plt.show()

# Graph showing the three scenarios together:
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
        ax.plot(days_s, dens_curr_s, "-", label="Current climate")
        ax.plot(days_s, dens_p2, "--", label="Scenario +2°C")
        ax.plot(days_s, dens_p4, ":", label="Scenario +4°C")

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Day of the year")
        ax.set_ylabel("Symbiont density (% of initial)")
        ax.set_ylim(-5, 105)
        ax.axhline(20.0, color="red", linestyle="-.", label="Bleaching threshold (20%)")
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/simulation_scenarios.png", dpi=300)
plt.show()