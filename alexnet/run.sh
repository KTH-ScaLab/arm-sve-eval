#!/bin/bash


# Job script for running

SUBMODULE_DIR="../submodule/darknet"

wget https://pjreddie.com/media/files/alexnet.weights
cd "$SUBMODULE_DIR" || { echo "Error: Failed to change directory to $SUBMODULE_DIR"; exit 1; }
./darknet classifier predict cfg/imagenet1k.data cfg/alexnet.cfg ../../alexnet/alexnet.weights data/dog.jpg
