#!/bin/bash


# Job script for running
# Define parameters
nnz_radius=(100 200 400 600 800 1000)
threads=72         # Set the desired number of threads
iterations=10       # Set the number of iterations
order=11 #2^(11)*2^(11) matrix
# Define make options
data_types=("float=0" "float=1")
make_options=("No_vector=1" "SVE=1" "")
repetition=1
# Loop over each data type

cp common/make.defs.gcc common/make.defs 
for data_type in "${data_types[@]}"; do
    echo "Compiling for data type: $data_type"

    # Loop over each make option
    for make_choice in "${make_options[@]}"; do
        echo "Building with make option: $make_choice"
        make clean  # Clean previous build artifacts
        make sparse $data_type $make_choice  # Run make with the current option

        # Loop over each matrix order
        for radius in "${nnz_radius[@]}"; do
            ./sparse $threads $iterations $order $radius $repetition
            echo "----------------------------------------"
        done
    done
done
#an example runnig command
#make dgemm float=1 SVE=1
#./dgemm 72 10 2000 16
