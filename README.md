# SVE benchmarks
This repository contains benchmarks for characterizing ARM SVE on Grace Hopper. The benchmarks are
  - Alexnet, Yolov3: Image classification and object detection from Darknet framework(modified, Apache License v2.0)
  - llm: pure C large language model(modified, MIT license)
  - fft-1d/fft-2d: FFT based on FFTW library
  - gemm, spmv-v2: general matrix matrix multiplication and Sparse matrix vector multiplication with scientific generated sparse matrix(modified, custom license)
  - jacobi2d: solves the 2D Poisson equation on the unit square
  - spmv-v1: modified from fait-maison-spmv
  - stream: CPU memory bandwidth (modified version of STREAM by John D. McCalpin, custom license)
  - qsim: batched qauntum simulation
    
libperf is lightweigt profiling tool to obtain PMU event from hardware counters within region of insterst. 

## publications
```
@inproceedings{shi2025arm,
  title={ARM SVE Unleashed: Performance and Insights Across HPC Applications on Nvidia Grace},
  author={Shi, Ruimin and Schieffer, Gabin and Gokhale, Maya and Lin, Pei-Hung and Patel, Hiren and Peng, Ivy},
  booktitle={European Conference on Parallel Processing},
  pages={33--47},
  year={2025},
  organization={Springer}
}
```
