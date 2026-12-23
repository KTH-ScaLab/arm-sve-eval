#!/bin/bash


# Job script for running
#!/bin/bash

# Define the STREAM folder and executable
EXEC="./stream_c.exe"

# Define the STREAM_ARRAY_SIZE values
ARRAY_SIZES=(1000000 10000000 100000000 1000000000 10000000000)

# Define the make options
MAKE_OPTIONS=("No_vector=1" "SVE=1" "ASIMD=1")

# Iterate over each ARRAY_SIZE
for SIZE in "${ARRAY_SIZES[@]}"; do
    # Iterate over each make option
    for OPT in "${MAKE_OPTIONS[@]}"; do
        echo "-----------------------------------------"
        echo "Using make option: $OPT"
        echo "-----------------------------------------"

        # Clean previous builds
        make clean $OPT

        # Compile with the current ARRAY_SIZE and make option
        make $OPT CFLAGS="-O3 -fopenmp -I../libperf ${CFLAGS} -DSTREAM_ARRAY_SIZE=$SIZE"

        # Check if compilation was successful
        if [ ! -x "$EXEC" ]; then
            echo "Error: Compilation failed for STREAM_ARRAY_SIZE=$SIZE with option $OPT"
            exit 1
        fi

        # Run the benchmark
        $EXEC
    done
done

# Return to the original directory
cd - || exit
