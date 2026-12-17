#!/usr/bin/env bash
set -e

cd "$(dirname "$0")"

mkdir -p bin results
gcc src/*.c -o bin/main -lm
./bin/main

python3 src/DHW.py
python3 src/scenario.py
python3 src/plot_results.py
