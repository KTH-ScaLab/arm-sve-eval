#!/bin/bash


# Job script for running 

FFTW_VERSION="3.3.10"
FFTW_URL="http://www.fftw.org/fftw-${FFTW_VERSION}.tar.gz"
FFTW_DIR=../submodule/fftw
SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

if (-d ../submodule/fftw); then
	if (ls /usr/local/lib | grep fftw); then
		echo "FFTW library found."
	fi
else
	cd ../submodule
	wget "$FFTW_URL" -O fftw.tar.gz
	tar -xzf fftw.tar.gz --transform="s/^fftw-3.3.10/fftw/"
	rm  fftw.tar.gz
fi
cd $SCRIPT_DIR

# Base configure options
BASE_CONFIGURE="./configure CC=gcc"
BASE_CFLAGS="-O3 -Ofast -fno-tree-vectorize -fno-tree-loop-vectorize -fno-tree-slp-vectorize -fomit-frame-pointer -mtune=native -fstrict-aliasing -fno-schedule-insns"

# Variants
declare -A VARIANTS
VARIANTS["SVE=1"]="$BASE_CFLAGS -march=armv8.5-a+sve"
VARIANTS["No_vector=1"]="$BASE_CFLAGS -fno-tree-vectorize -fno-tree-loop-vectorize -fno-tree-slp-vectorize"
VARIANTS["asimd=1"]="$BASE_CFLAGS"

#change these paramemter to change the problem size
row=8192
col=8192

# Loop through configurations
for variant in "${!VARIANTS[@]}"; do
    echo "Building FFTW with $variant configuration..."
    cd $FFTW_DIR
    ${BASE_CONFIGURE} CFLAGS="${VARIANTS[$variant]}" > /dev/null 2>&1
    make -j$(nproc) > /dev/null 2>&1
    sudo make install > /dev/null 2>&1
    if [ $? -ne 0 ]; then
        echo "Installation failed for $variant. Exiting."
        exit 1
    fi

    cd $SCRIPT_DIR
    make clean
    make $variant
    ./fft2d $row $col

done



