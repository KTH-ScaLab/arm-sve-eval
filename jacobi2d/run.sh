#!/bin/bash

# Define parameters
sizes=(8192 16384 32768)
block_size=128
radius=4
iterations=10

# Define make options (you can add more make choices here if needed)
make_options=("No_vector=1" "SVE=1" "")  # Added SVE=1 option

# Loop over each make option
for make_choice in "${make_options[@]}"; do
    echo "Building with make option: $make_choice"
    make clean  # Clean previous build artifacts
    make $make_choice  # Run make with the current choice
    
    # Loop over each size and run the command
    for size in "${sizes[@]}"; do
        ./jacobi_task -n "$size" -b "$block_size" -r "$radius" -i "$iterations"
        echo "----------------------------------------"
    done
done

