#include <iostream>
#include <fftw3.h>
#include <cstdlib>
#include <chrono>
extern "C" {
#include "myperf.h"
}

const int TRIALS = 10;
void fft_with_fftw_2d(fftw_complex *input,fftw_complex *output,int N, int M) {


    // Plan the 2D FFT
    fftw_plan plan = fftw_plan_dft_2d(N, M, input, output, FFTW_FORWARD, FFTW_ESTIMATE);


    // Execute the FFT
    fftw_execute(plan);


    // Clean up
    fftw_destroy_plan(plan);
}

int main(int argc, char *argv[]) {

    long int sum=0;
    long int duration=0;
    // Convert command-line arguments to integers for FFT size
    int fd[TOTAL_EVENTS];                                                   
    int id[TOTAL_EVENTS]; 
    configure_measure(fd,id);
    
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <rows> <columns>" << std::endl;
        return 1;
    }

    // Convert command-line arguments to integers for FFT size
    int N = std::atoi(argv[1]);  // Number of rows
    int M = std::atoi(argv[2]);  // Number of columns

    if (N <= 0 || M <= 0) {
        std::cerr << "Please provide valid positive integers for rows and columns." << std::endl;
        return 1;
    }
    fftw_complex *input, *output;
    input = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N * M);
    output = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N * M);

    // Generate random data (this is not part of the timing)
    for (int i = 0; i < N * M; ++i) {
        input[i][0] = static_cast<double>(rand()) / RAND_MAX;  // Real part
        input[i][1] = static_cast<double>(rand()) / RAND_MAX;  // Imaginary part
    }



    // Call the 2D FFT function
    for(int i = 0; i < TRIALS; i++)
    {
	    // Measure the start time (excluding data generation)
            auto start_time = std::chrono::high_resolution_clock::now();
	    start_measure(fd);

	    fft_with_fftw_2d(input,output,N, M);
             
	    stop_measure(fd);
	    // Measure the end time
            auto end_time = std::chrono::high_resolution_clock::now();

            // Compute the elapsed time in milliseconds
	    duration = (std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count());
	    sum = sum + duration;
    }

    std::cout << "average execution time: " << (double)(sum/(TRIALS*1000.0)) <<" s."<< std::endl;
    print_results(fd,id);
    close_measure(fd);
    fftw_free(input);
    fftw_free(output);
    return 0;
}

