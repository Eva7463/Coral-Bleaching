# Modeling of bleaching in the Red Sea

## Project Description

The purpose of this project is to develop a simplified model that allows for a comparison of coral bleaching in two different locations in the Red Sea: Eilat and Al Wajh. Two coral genera are considered: *Pocillopora* and *Acropora*.
The model uses data on symbiotic algae density to solve an ordinary differential equation (ODE) with Euler’s method. Historical sea surface temperatures (between 2000 and 2018) are used to determine the critical temperature for each location by calculating the maximum monthly mean (MMM) and increasing it by one degree. 
Our objective is to assess how well a simple temperature-driven model can predict differences in coral bleaching risk between the two locations, by comparing the model's predictions with observed bleaching data. Additionally, we will use different temperature scenarios to evaluate the potential for future bleaching in Eilat and Al Wajh. 

### Input files (`data/`)

| File | Description |
| :--- | :--- |
| `data_clear.csv` | Experimental measures of symbiotic algal densities for *Pocillopora* and *Acropora* in Eilat and Al Wajh at four temperatures (30°C, 33°C, 36°C, and 39°C). Used to calibrate the model. |
| `data_temp.csv` | Historical monthly sea surface temperatures (2000–2018) in Eilat and Al Wajh. Used to calculate the critical temperature for each location and build future scenarios. |
| `daily_temp.csv` | Daily sea surface temperatures (2000–2018) in Eilat and Al Wajh. Only the year 2015 is used to compute Degree Heating Weeks (DHW) and run annual simulations under the three scenarios. |

### Output files

| File | Description |
| :--- | :--- |
| `calibrated_k.csv` | Best-fitting `k` value for each site and genus. |
| `curves.csv` | Mean experimental symbiont density and corresponding simulated value using the calibrated `k` for each site and genus. |
| `dhw.csv` | Daily Degree Heating Week values for each site and scenario (current, +2°C, and +4°C). |
| `errors.csv` | RMSE value for each tested `k` value. |
| `scenarios.csv` | Simulated daily symbiont density over one year for each site and scenario. |
| `density_curves.png` | Comparison between experimental symbiont densities and those simulated with the calibrated `k`. |
| `dhw_scenario.png` | DHW values for each scenario alongside two DHW thresholds. |
| `error_curves.png` | RMSE across all tested `k` values; the minimum indicates the best fit. |
| `simulation_plus2.png` | Comparison of the current (2015) climate versus the +2°C scenario (with bleaching threshold). |
| `simulation_plus4.png` | Comparison of the current (2015) climate versus the +4°C scenario (with bleaching threshold). |
| `simulation_scenarios.png` | Combined plot comparing the current, +2°C, and +4°C scenarios. |

### Report
The final report is can be found in `docs/[report.pdf]`.

## Running the program

### Dependencies

* **C compiler:** GCC

* **Shell:** Bash (to execute the automation script)

* **Python 3** (versions 3.8.10 and 3.14.3) with the following external packages:
  * `numpy`
  * `matplotlib`
  * `pandas`

### Build

To compile the C program, open a new terminal in the `Coral-Bleaching` folder and run this command:

```bash
mkdir -p bin results
gcc src/*.c -o bin/main -lm
```

### Execute

Once the program is compiled, run this command:  

```bash
mkdir -p results && ./bin/main && python3 src/DHW.py && python3 src/scenario.py && python3 src/plot_results.py
```

This command will run the calcul read the CSV files and generate the figures. All output files will be generated to “results/”.

Alternatively, you can compile and run the full pipeline in one step using the provided script:

```bash
bash run.sh
```

This runs the calculations, reads the generated CSV files, and saves all output files and figures to `results/`.

## Contributors

* Eva Labourey
* Lana Eschmann

## Acknowledgments

### Data sources

* **Eilat and Al Wajh temperatures:** found on Copernicus (*Global Ocean OSTIA Sea Surface Temperature and Sea Ice Reprocessed*), a free account had to be created in order to download the data

* **Symbiont densities:** found on BCO-DMO (*Coral physiology data — chlorophyll a, symbiont densities — on four collected coral species from six sites in the Red Sea from 2018 to 2020*)

### Code

* `read_file` structure inspired by the in-class exercise *"les séismes"*.

ChatGPT (OpenAI) and Gemini 4 (Hydrogen and Neon, Google) were used to assist with the following parts of our coding : 

* `plot_results.py`, `scenario.py`, and `DHW.py`: helped generating parts of the Python scripts to visualise the results. 

* `main.c`: helped implement some C functions, including using `fopen()`, verifying that all files had been opened successfully, and reviewing the code. 

* `find_k.c`: for the calibration of `k`, the idea to calibrate the k-values using our differential equations came from the authors, but the LLMs were used to determine the range of `k` values to test them in the function and the increment of `1e-4` used for the calibration.  

* `bleaching.c`: the LLMs gave the idea to set `A_crit = fraction_remaining * A0`. The threshold at which corals suffer of bleaching was set by the authors.

* `data_temp.csv` and `daily_temp.csv`:the authors downloaded the open data from EU Copernicus Marine Service Information and the LLMs were used to create CSV files containing the right values and to calculate each monthly mean.

* More generally, they were used to proofread the code and suggest corrections as well as clean up the formatting of our README.