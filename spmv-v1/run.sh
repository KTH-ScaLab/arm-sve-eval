#!/bin/bash


# Job script for running 
#download the dataset
if [ -d "Hardesty3" ]; then
    echo "Dataset already exists in the folder: Hardesty3"
else
    echo "Dataset not found. Downloading..."
    wget https://suitesparse-collection-website.herokuapp.com/MM/Hardesty/Hardesty3.tar.gz
    tar -xvzf Hardesty3.tar.gz
    rm Hardesty3.tar.gz 
fi
#compile 
make double #(SVE=1/No_vector=1,default ASIMD) DATA type is double version
#run
./run_double Hardesty3/Hardesty3.mtx csr
