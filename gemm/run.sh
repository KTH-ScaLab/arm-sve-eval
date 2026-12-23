#!/bin/bash

# Define parameters
matrix_orders=(2000 4000 6000 8000 10000 12000)
threads=1         # Set the desired number of threads
iterations=10       # Set the number of iterations
tile_size=16       # Set tile size (optional, can be omitted if not needed)

# Define make options
data_types=("float=0" "float=1")
make_options=("No_vector=1" "SVE=1" "")

# Loop over each data type
for data_type in "${data_types[@]}"; do
    echo "Compiling for data type: $data_type"
    
    # Loop over each make option
    for make_choice in "${make_options[@]}"; do
        echo "Building with make option: $make_choice"
        make clean  # Clean previous build artifacts
        make gemm $data_type $make_choice  # Run make with the current option

        # Loop over each matrix order
        for order in "${matrix_orders[@]}"; do
            ./gemm $threads $iterations $order $tile_size
            echo "----------------------------------------"
        done
    done
done
#an example runnig command 
#make dgemm float=1 SVE=1
#./dgemm 72 10 2000 16
