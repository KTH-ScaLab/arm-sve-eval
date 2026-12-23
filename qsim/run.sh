#!/bin/bash


# Job script for running
#!/bin/bash

cp gate_benchmark.cpp ../submodule/batched-qsim-ve/src
mkdir build 
cp gate_benchmark.cpp ../submodule/batched-qsim-ve 
cd build
echo "no vectorization version"
cmake -DCMAKE_CXX_FLAGS="-I../../libperf -fno-tree-vectorize -fno-tree-loop-vectorize -fno-tree-slp-vectorize -fopenmp" .. #no_vector
#cmake -DCMAKE_CXX_FLAGS="-march=armv8.5-a+sve -mcpu=neoverse-v2 -fopenmp" #sve
#cmake -DCMAKE_CXX_FLAGS="-march=armv8.5-a+asimd -mcpu=neoverse-v2 -fopenmp" #asim
make
cd ..
./run_rx.sh

