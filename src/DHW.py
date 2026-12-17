# Degree Heating Week
# calculates the heat-stress build up over time in a coral (over a 12-week window)
# formula from NOAA coral reef watch
# DHW = sum over i of (hotspot(i)/7)
# where hotspot(t) = T(t) - MMM but only counted if T(t) > T_crit

import csv
import matplotlib.pyplot as plt

# Open the results calculated in main for the DHW and the scenarios
with open("results/dhw.csv", "r", encoding="utf-8-sig") as f:
    dhw_data = list(csv.DictReader(f))

# First graph: evolution of the DHW over 2015 in Eilat and Al Wajh
sites: list[str] = []
for row in dhw_data:
    if row["Site"] not in sites:
        sites.append(row["Site"])

fig, axes = plt.subplots(1, 2, figsize=(11, 4.5))

for i, site_name in enumerate(sites):
    days: list[int] = []        # Will contain the number of each day
    dhw_curr: list[float] = []  # Will contain the DHW values of the current scenario (2015)
    dhw_p2: list[float] = []
    dhw_p4: list[float] = []
    mmm = 0.0       # Initialize Maximum Monthly Mean

    for row in dhw_data:
        if row["Site"] == site_name:    # Treat only the lines corresponding to the current site
            mmm = float(row["MMM"])     
            days.append(int(row["Day"]))
            dhw_curr.append(float(row["Current"]))
            dhw_p2.append(float(row["Plus2"]))
            dhw_p4.append(float(row["Plus4"]))

    ax = axes[i]
    ax.plot(days, dhw_curr, "-", label="Current climate")   # Trace the current climate curve
    ax.plot(days, dhw_p2, "--", label="Scenario +2°C")
    ax.plot(days, dhw_p4, ":", label="Scenario +4°C")

    ax.axhline(4.0, color="orange", linestyle="-.", label="DHW = 4 (Bleaching)")    # Set the visual aspect of the line
    ax.axhline(8.0, color="red", linestyle="-.", label="DHW = 8 (Mortality)")

    ax.set_title(f"{site_name} (MMM = {mmm:.2f}°C)")
    ax.set_xlabel("Day of the year")
    ax.set_ylabel("DHW (°C-weeks)")
    ax.legend()
    ax.grid(alpha=0.3)

plt.tight_layout()      # Keep figures and labels from overlapping
plt.savefig("results/dhw_scenarios.png", dpi=300)
plt.show()