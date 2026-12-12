from pathlib import Path
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent.parent
df_k = pd.read_csv(ROOT / "results" / "calibrated_.csv")