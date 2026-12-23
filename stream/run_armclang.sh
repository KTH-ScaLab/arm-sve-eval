#!/bin/bash


# Job script for running
#!/bin/bash

# Define the STREAM folder and executable
EXEC="./stream_c.exe"

DTYPE_OPTIONS=("-DSTREAM_TYPE=__fp16" "-DSTREAM_TYPE=float" "-DSTREAM_TYPE=double")
MAKE_OPTIONS=("No_vector=1" "SVE=1" "ASIMD=1")
echo "read() may be very slow, 'print_reasults()' can be commented and use end-to-end perf stat -e instructions"
for DTYPE in "${DTYPE_OPTIONS[@]}"; do
    for OPT in "${MAKE_OPTIONS[@]}"; do
        echo "-----------------------------------------"
        echo "Using make option: $DTYPE $OPT "
        echo "-----------------------------------------"

        # Clean previous builds
        make clean 

        # Compile with the current ARRAY_SIZE and make option
        make CC=armclang $OPT CFLAGS="-O3 -fopenmp -Rpass=loop-vectorize -Rpass-analysis=loop-vectorize -I../libperf -DSTREAM_ARRAY_SIZE=10000000 $DTYPE"

        # Check if compilation was successful
        if [ ! -x "$EXEC" ]; then
            echo "Error: Compilation failed for $DTYPE with option $OPT"
            exit 1
        fi

        # Run the benchmark
        $EXEC
    done
done
# Return to the original directory
cd - || exit
