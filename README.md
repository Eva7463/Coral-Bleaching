# Modeling of bleaching in the Red Sea

## Project Description

The purpose of this project is to develop a simplified model that allows for a comparison of coral bleaching in two different locations in the Red Sea: Eilat and Al Wajh. Two coral genera are considered: Pocillopora and Acropora.
The model uses data on symbiotic algae density to solve an ordinary differential equation (ODE) with Euler’s method. Historical sea surface temperatures (between 2000 and 2018) are used to determine the critical temperature for each location by calculating the maximum monthly mean (MMM) and increasing it by one degree. 
Our objective is to assess how well a simple temperature-driven model can predict differences in coral bleaching risk between the two locations, by comparing the model's predictions with observed bleaching data. Additionally, we will use different temperature scenarios to evaluate the potential for future bleaching in Eilat and Al Wajh. 

### Input files

data_clear.csv: Experimental measures of symbiotic algal densities for Pocillopora and Acropora in Eilat and Al Wajh, at four different temperatures (30℃, 33℃, 36℃ and 39℃). These data are used to calibrate the model.

data_temp.csv: Historical monthly sea surface temperatures from 2000 to 2018, in Eilat and Al Wajh. These data are used to calculate the critical temperature for each location, and to help model future scenarios.

daily_temp.csv: Daily sea surface temperatures from 2000 to 2018, in Eilat and Al Wajh. Only the year 2015 is used, to calculate the Degree Heating Weeks and to run the annual simulation under the three warming scenarios.

### Output files

calibrated_k.csv: best-fitting k for each site and genera

curves.csv: mean symbiont density value from our data and the corresponding value calculated by our k for each site and genera

dhw.csv: degree heating week value for each day, site and scenario (current, +2 and +4)

errors.csv: RMSE value for each k tested

scenarios.csv: supposed symbiont density value for each day of a simulated year depending on the site and scenario

density_curves.png: comparison between our experimental symbiont density values and the ones simulated by our k-value

dhw_scenario.png: graph showing the degree heating week values for each of our scenarios as well as two DHW thresholds

error_curves.png: shows all tested ks, we can see the best-fitting one at the minima

simulation_plus2.png: comparison between our model of current (2015) climate versus a +2°C scenario (shows the bleaching threshold)

simulation_plus4.png: comparison between our model of current climate versus a +4°C scenario (shows the bleaching threshold)

simulation_scenarios.png: shows our two simulations and our current scenario on the same graph

### Report

## Running the program

### Dependencies

C compiler (GCC)

Shell

Python 3 (versions 3.8.10 and 3.14.3), with the follwing external packages:

- NumPy

- Matplotlib

- Pandas

### Build

To compile the C program, open a new terminal in the Coral-Bleaching folder and run this command:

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

Eva Labourey
Lana Eschmann

## Acknowledgments

### Data sources

Eilat and Al Wajh temperatures: found on Copernicus (Global Ocean OSTIA Sea Surface Temperature and Sea Ice Reprocessed), we had to create a free account in order to download the data

Symbiont densities: found on BCO-DMO (Coral physiology data (chlorophyll a, symbiont densities) on four collected coral species from six sites in the Red Sea from 2018 to 2020)

### Code

- read_file structure inspired by the in-class exercise "les séismes"

ChatGPT (OpenAI) and Gemini 4 - Hydrogen and Neon - were used to assist with the following parts of our coding : 

- plot_results.py, scenarios.py and DHW.py : Helped generating parts of the Python scripts that visualise the results. 

- main.c : Used to implement some C functions; it helped us use the fopen() function. It also suggested verifying that all files had been opened successfully. It also helped us review the code. 

- find_k.c : For the calibration of k, the idea to calibrate the k-values using our differential equations came from the authors, but the LLMs were used to determine the range of k-values to test them in the function and the increment of 10^⁻4 used for the calibration.  

- bleaching.c : the LLMs gave the idea to set A_crit = fraction_remaining * A0. The threshold at which corals suffer of bleaching was set by the authors.

- data_temp.csv and daily_temp.csv : the authors downloaded the open data from EU Copernicus Marine Service Information and the LLMs were used to create CSV files containing the right values and to calculate each monthly mean.