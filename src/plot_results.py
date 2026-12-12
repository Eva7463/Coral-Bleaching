#graphique 1: densités mesurées et simulées

import pandas as pd # lire et manipuler données des fichiers csv
import matplotlib.pyplot as plt #créer graphiques

curves = pd.read_csv("results/curves.csv") #lit le fichier généré avec le programme C

sites = ["Eilat", "AlWajh"]
species = ["Pocillopora", "Acropora"]

fig, axes = plt.subplots(2, 2, figsize=(11, 8)) #crée une grande figure contenant 4 petits graphiques 
#(2,2 veut dire 2 lignes 2 colonnes et 11,8 définit la taille de la figure)
#pour l'instant, 4 graphiques encore vides 

for i, site in enumerate(sites):

    for j, genus in enumerate(species): #en tout ça l'executera 4 fois

        data = curves[(curves["Site"] == site) & (curves["Species"] == genus)].sort_values("Temperature") 
        #filtre les données selon le site et le genre de corail
        #sort_values classe les ligne par temp. croissante, pour que les pts soient reliés dans le bon ordre

        ax = axes[i, j]

        ax.plot(data["Temperature"].to_numpy(), data["Measured"].to_numpy(), "o-", label="Experimental") #de la syntaxe ax.plot(x, y, style, label). o- c'est pour points ronds reliés par une ligne continue
        ax.plot(data["Temperature"].to_numpy(), data["Simulated"].to_numpy(), "s--", label="Simulated")#même principe avec colonne simulated. s-- pour points carrés reliés par ligne discontinue
        # .to_numpy: Convert pandas Series to NumPy arrays for compatibility with Matplotlib
        
        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("Temperature (°C)")
        ax.set_ylabel("Symbiont density")
        ax.legend()
        ax.grid(alpha=0.3) #ajoute une grille pour faciliter lecture des valeurs (à voir si on laisse)

plt.tight_layout() #ajuste les espaces entre les graphiques
plt.savefig("results/density_curves.png", dpi=300) #enregistre la figure sous forme d'image. dpi=300:résolution de l'image
plt.show() #affiche figure à l'écran

#graphique 2: erreurs en fct de k (abscisse = différentes valeurs de k testées, ordonnées = erreur RMSE associée à chaque valeur de k)
# + on aura une droite verticale indiquant le meilleur k

errors = pd.read_csv("results/errors.csv") #on lit les fichiers, ici toutes les valeurs de k + leurs erreurs correspondantes.
calibrated = pd.read_csv("results/calibrated_k.csv") #contient les 4 meilleurs valeurs de k (une pour chaque site-genre)
#on a besoin des 2 car on veut a la fos tracer la courbe complète de l'erreur mais aussi indiquer son min.

fig, axes = plt.subplots(2, 2, figsize=(11, 8)) #pareil que pour graphique 1

for i, site in enumerate(sites):

    for j, genus in enumerate(species):

        data = errors[(errors["Site"] == site) & (errors["Species"] == genus)]
        #ici on n'utilise pas .sort_values() car C écrit deja les k dans l'ordre croissant

        best = calibrated[(calibrated["Site"] == site) & (calibrated["Species"] == genus)]

        best_k = best["k"].iloc[0] #on ne cherche pas le meilleur k il est déjà calculé, on le récupère juste

        ax = axes[i, j] #on sélectionne celui qu'on est en train de remplir

        ax.plot(data["k"].to_numpy(), data["RMSE"].to_numpy()) #on trace RMSE = f(k)
        #.to_numpy: comme avant, assure compatibilité avec version de Mstplotlib

        ax.axvline(best_k,linestyle="--",label=f"Best k = {best_k:.4f}")
        #ax.axvline permet de tracer une droite verticale à une certaine valeur de x (ici Best_k)
        #label = texte qui apparaitra dans la légende

        ax.set_title(f"{site} - {genus}")
        ax.set_xlabel("k")
        ax.set_ylabel("RMSE")
        ax.set_xlim(0, 0.05) #on affiche juste les valeurs de k entre 0 et 0.05 (sinon, comme notre k = env. 0.007 il sera tout écrasé à gauche)
        #légende : zoom around the minimum to better visualise the optimal k
        ax.legend()
        ax.grid(alpha=0.3)

plt.tight_layout()
plt.savefig("results/error_curves.png", dpi=300)
plt.show()