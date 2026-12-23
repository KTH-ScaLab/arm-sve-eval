#!/bin/bash


# Job script for running 
cd llm.c
#using OMP_NUM_THREADS to set mutiple threads
OMP_NUM_THREADS=1 ./train_gpt2
