# Figure 1: measured and simulated symbiont densities

import pandas as pd 
import matplotlib.pyplot as plt 

curves = pd.read_csv("results/curves.csv")

# Read experimental replicates to compute error bars:
raw = pd.read_csv("data/data_clear.csv", header=None)
replicates = pd.DataFrame({
    "Site": raw.iloc[:, 3].astype(str).str.strip().str.replace(" ", "", regex=False),
    "Temperature": pd.to_numeric(raw.iloc[:, 4], errors="coerce"),
    "Species": raw.iloc[:, 5].astype(str).str.strip(),
    "Density": pd.to_numeric(raw.iloc[:, 9], errors="coerce"),
}).dropna(subset=["Temperature", "Density"])

sd_dict = (replicates.groupby(["Site", "Species", "Temperature"])["Density"].std(ddof=1).fillna(0.0).to_dict())     # Compute sample standard deviation:

# List of study sites
sites = ["Eilat", "AlWajh"] 

# List of coral genera
species = ["Pocillopora", "Acropora"] 

fig, axes = plt.subplots(2, 2, figsize=(11, 8)) 


for i, site in enumerate(sites):

    for j, genus in enumerate(species): 

        # Filter the data for the current site and genus
        data = curves[(curves["Site"] == site) & (curves["Species"] == genus)].sort_values("Temperature") 

        temps = data["Temperature"].to_numpy(dtype=float)
        measured = data["Measured"].to_numpy(dtype=float)
        simulated = data["Simulated"].to_numpy(dtype=float)

        # Match each temperature with the standard deviation of its experimental replicates
        site_key = site.strip().replace(" ", "")
        stds = [sd_dict.get((site_key, genus.strip(), float(t)), 0.0) for t in temps]

        # Select the subplot corresponding to the current site-genus combination 
        ax = axes[i, j]

        # Plot the measured algae densities with error bars (mean ± 1 SD)
        ax.errorbar(temps,measured,yerr=stds,fmt="o-",capsize=4,label="Experimental (mean ± SD)",)

        ax.plot(temps, simulated, "s--", label="Simulated")
       
        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Temperature (°C)")
        ax.set_ylabel("Symbiont density (cells/cm²)")
        ax.legend()

        ax.grid(alpha=0.3) 


plt.tight_layout() 
plt.savefig("results/density_curves.png", dpi=300) 
plt.show()

# Figure 2: Root Mean Square Erro (RMSE) as a function of the thermal sensitivity coefficient k 
# The optimal k-value is the value that minimises the RMSE between the measured and simulated densities.
# In each subplot, a vertical dashed line indicates the optimal k-value

errors = pd.read_csv("results/errors.csv") 

calibrated = pd.read_csv("results/calibrated_k.csv") 

fig, axes = plt.subplots(2, 2, figsize=(11, 8)) 

for i, site in enumerate(sites):

    for j, genus in enumerate(species):

        # Filter the RMSE data for the current site-genus combination
        # No sorting is needed, as the k values are already written in ascending order by the C program 
        data = errors[(errors["Site"] == site) & (errors["Species"] == genus)]

        best = calibrated[(calibrated["Site"] == site) & (calibrated["Species"] == genus)]
 
        best_k = best["k"].iloc[0] 

        ax = axes[i, j] 

        # Plot the RMSE as a function of k 
        ax.plot(data["k"].to_numpy(), data["RMSE"].to_numpy()) 

        # Draw a vertical dashed line at the optimal k-value 
        ax.axvline(best_k,linestyle="--",label=f"Best k = {best_k:.4f}")

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("k")
        ax.set_ylabel("RMSE")

        ax.set_xlim(0, 0.05) 
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/error_curves.png", dpi=300)
plt.show()