#!/bin/bash


# Job script for running 
SUBMODULE_DIR="../submodule/darknet"

wget https://pjreddie.com/media/files/yolov3.weights
cd "$SUBMODULE_DIR" || { echo "Error: Failed to change directory to $SUBMODULE_DIR"; exit 1; }
./darknet detect cfg/yolov3.cfg ../../yolov3/yolov3.weights data/dog.jpg

mv predictions.jpg ../../yolov3
