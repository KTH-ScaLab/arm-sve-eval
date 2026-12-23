CC = gcc
CXX = g++
CFLAGS = -O3 -fopenmp

verbose=0
ifeq ($(verbose),1)
	CFLAGS +=-fopt-info-vec-missed -fopt-info-vec
endif

SVE=0
ifeq ($(SVE),1)
	 CFLAGS += -march=armv8.5-a+sve
endif

No_vector=0
ifeq ($(No_vector),1)
	CFLAGS += -fno-tree-vectorize -fno-tree-loop-vectorize -fno-tree-slp-vectorize 
endif


fft2d: fftw_fft_2d.cpp
	$(CXX) $(CFLAGS) -I../libperf fftw_fft_2d.cpp -o fft2d -lfftw3 -L../libperf -lmyperf
clean:
	rm -f fft2d *.o

