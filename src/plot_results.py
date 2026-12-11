#graphique 1: densités mesurées et simulées

import pandas as pd # lire et manipuler données des fichiers csv
import matplotlib.pyplot as plt #créer graphiques

curves = pd.read_csv("results/curves.csv") #lit le fichier généré avec le programme C

sites = ["Eilat", "AlWajh"]
species = ["Pocillopora", "Acropora"]

fig, axes = plt.subplots(2, 2, figsize=(11, 8)) #crée une grande figure contenant 4 petits graphiques (2,2 veut dire 2 lignes 2 colonnes et 11,8 définit la taille de la figure)
#pour l'instant, 4 graphiques encore vides 

for i, site in enumerate(sites):

    for j, genus in enumerate(species): #en tout ça l'executera 4 fois

        data = curves[(curves["Site"] == site) & (curves["Species"] == genus)].sort_values("Temperature") #filtre les données selon le site et le genre de corail. 
        #sort_values classe les ligne par temp. croissante, pour que les pts soient reliés dans le bon ordre

        ax = axes[i, j]

        ax.plot(data["Temperature"], data["Measured"], "o-", label="Experimental") #de la syntaxe ax.plot(x, y, style, label). o- c'est pour points ronds reliés par une ligne continue

        ax.plot(data["Temperature"],data["Simulated"],"s--",label="Simulated") #même principe avec colonne simulated. s-- pour points carrés reliés par ligne discontinue

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Temperature (°C)")
        ax.set_ylabel("Symbiont density")
        ax.legend()
        ax.grid(alpha=0.3) #ajoute une grille pour faciliter lecture des valeurs (à voir si on laisse)

plt.tight_layout()
plt.savefig("results/density_curves.png", dpi=300)
plt.show()