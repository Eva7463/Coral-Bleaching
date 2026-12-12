from pathlib import Path
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import csv

with open("results/calibrated_k.csv", "r") as f:
    calibrated_k = list(csv.DictReader(f))      # lit le fichier en mode dictionnaire

with open("results/curves.csv", "r") as f:
    curves = list(csv.DictReader(f))

with open("data/data_temp.csv", "r", encoding="utf-8-sig") as f:
    data_temp = list(csv.DictReader(f, delimiter="\t", skipinitialspace=True))

temp_2011_Al_Wajh = []
temp_2011_Eilat = []

print(list(data_temp[0].keys()))

for row in data_temp:
    if row["Année"] == "2011":
        val_aw = row["SST Al Wajh (°C)"].strip()
        val_ei = row["SST Eilat (°C)"].strip()

        if val_aw != "":
            temp_2011_Al_Wajh.append(float(val_aw))
        if val_ei != "":
            temp_2011_Eilat.append(float(val_ei))

print("Al Wajh :", len(temp_2011_Al_Wajh), "mois ->", temp_2011_Al_Wajh)
print("Eilat   :", len(temp_2011_Eilat), "mois ->", temp_2011_Eilat)

for row in data_temp:
    if row["Année"] == "2011":
        temp_2011_Al_Wajh.append(float(row["SST Al Wajh (°C)"]))
        temp_2011_Eilat.append(float(row["SST Eilat (°C)"]))        

print(temp_2011_Al_Wajh)