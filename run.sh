#!/bin/bash
set -e

echo "=== Building Project ==="
mkdir -p build
cd build
cmake ..
make -j4

echo "=== Running MPI Execution ==="
mpirun -np 4 ./main

echo "=== Generating Visuals ==="
python3 ../plot_norms.py

echo "=== Done! ==="
