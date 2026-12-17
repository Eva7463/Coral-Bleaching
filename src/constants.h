// Constants of the model: every fixed value used in main.c is defined here, in one place.

#ifndef CONSTANTS_H
#define CONSTANTS_H

// Input data files:
#define DATA_DAILY_TEMP "data/daily_temp.csv"
#define DATA_MONTHLY_TEMP "data/data_temp.csv"
#define DATA_DENSITIES "data/data_clear.csv"

// Output result files:
#define RESULTS_K "results/calibrated_k.csv"
#define RESULTS_CURVES "results/curves.csv"
#define RESULTS_ERRORS "results/errors.csv"
#define RESULTS_SCENARIOS "results/scenarios.csv"
#define RESULTS_DHW "results/dhw.csv"

// Maximum number of values that the arrays can store:
#define MAX_MONTHLY_TEMPS 500
#define MAX_DAILY_TEMPS 10000
#define MAX_DENSITIES 500

// Number of sites, coral genera and experimental temperatures:
#define NUM_SITES 2
#define NUM_SPECIES 2
#define NUM_TEMPERATURES 4

// Historical monthly temperatures: 19 years (2000 to 2018), 12 values per year:
#define NUM_YEARS 19
#define MONTHS_PER_YEAR 12
#define MONTHLY_TEMPS_EXPECTED (NUM_YEARS * MONTHS_PER_YEAR)

// Year of the daily temperatures used for the DHW and the annual simulation:
#define SIMULATION_YEAR 2015

// Time conversion:
#define HOURS_PER_DAY 24.0
#define DAYS_PER_WEEK 7.0

// Temperatures used in the experiments, in [°C] (the first one is the reference):
#define EXPERIMENT_TEMPS {30.0, 33.0, 36.0, 39.0}

// Thermal threshold: Tcrit = MMM + MMM_OFFSET, in [°C]:
#define MMM_OFFSET 1.0

// Degree Heating Weeks: length of the rolling window, in days (12 weeks):
#define DHW_WINDOW_DAYS 84

// Warming scenarios, in [°C] added to the daily temperatures:
#define WARMING_PLUS2 2.0
#define WARMING_PLUS4 4.0

// Number of scenarios simulated (current, +2°C, +4°C):
#define NUM_SCENARIOS 3

// Growth rate of the symbionts, per hour:
#define GROWTH_RATE (0.05 / HOURS_PER_DAY)

// Duration of the experimental heat exposure, in hours:
#define EXPERIMENT_DURATION 18.0

// Number of time steps used in Euler's method:
#define EULER_STEPS 1800

// Calibration of k: step between two tested values, and number of steps.
// The values tested go from 0 to K_STEPS * K_STEP = 2.0:
#define K_STEP 1e-4
#define K_STEPS 20000

// Duration of the hypothetic heat exposure used to find the bleaching temperature, in hours:
#define BLEACHING_DURATION 72.0

// Fraction of remaining symbionts below which the coral is considered bleached:
#define BLEACHING_THRESHOLD 0.2

// Search of the bleaching temperature: first temperature tested, step between two tested temperatures (in [°C]) and number of steps.
// The last temperature tested is BLEACHING_T_MIN + BLEACHING_T_STEPS * BLEACHING_T_STEP = 39°C:
#define BLEACHING_T_MIN 30.0
#define BLEACHING_T_STEP 0.01
#define BLEACHING_T_STEPS 900

#endif
