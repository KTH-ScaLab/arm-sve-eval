#!/bin/bash


# Job script for running
# Define parameters
nnz_radius=200
threads=1         # Set the desired number of threads
iterations=10       # Set the number of iterations
order=9 #2^(9)*2^(9) matrix
# Define make options
data_types=("__fp16" "float" "double")
make_options=("No_vector=1" "SVE=1")
rep=(1 4 8 16 32 64)

# Loop over each make option
# Loop over each data type
cp common/make.defs.arm common/make.defs

for data_type in "${data_types[@]}"; do
	echo "Compiling for data type: $data_type"
	sed -i "/#define TYPE/c#define TYPE $data_type" sparse.c
	
	for rep_times in "${rep[@]}"; do
		sed -i "/for(int ii=0;/cfor(int ii=0; ii<$rep_times;ii++)" sparse.c
		
		for make_choice in "${make_options[@]}"; do
			echo "Building with make option: $make_choice"
			make clean  > /dev/null 2>&1 # Clean previous build artifacts
			make sparse $make_choice > /dev/null 2>&1 

     	# Run make with the current option -s

        # Loop over each matrix order
			for radius in "${nnz_radius[@]}"; do
				./sparse $threads $iterations $order $radius
				echo "----------------------------------------"
			done
		done
	done
done
#an example runnig command
#make dgemm float=1 SVE=1
#./dgemm 72 10 2000 16
