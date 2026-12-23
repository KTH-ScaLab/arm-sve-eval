CC = gcc
CFLAGS = -O3 -fopenmp -I../libperf -DSTREAM_ARRAY_SIZE=100000000

ifeq ($(CC),armclang)
  # Update CFLAGS if armclang is used
  CFLAGS = -O3 -fopenmp -Rpass=loop-vectorize -Rpass-analysis=loop-vectorize -I../libperf -DSTREAM_ARRAY_SIZE=1000000000
endif

verbose=0
ifeq ($(verbose),1)
	CFLAGS +=-fopt-info-vec-missed -fopt-info-vec
endif

SVE=0
ifeq ($(SVE),1)
  ifeq ($(CC),armclang)
	 CFLAGS += -march=armv8.5-a+sve
  else
 	 CFLAGS += -march=armv8.5-a+sve
  endif
endif

No_vector=0
ifeq ($(No_vector),1)
  ifeq ($(CC),armclang)
	CFLAGS += -march=armv8.5-a+nosimd -fno-vectorize -fno-slp-vectorize
  else
	CFLAGS += -fno-tree-vectorize -fno-tree-loop-vectorize -fno-tree-slp-vectorize 
  endif
endif


all: libperf stream_c.exe

libperf:
	$(MAKE) -C ../libperf CC=$(CC)
stream_c.exe: stream.o 
	$(CC) -fopenmp stream.o -o stream_c.exe -lmyperf -L../libperf
stream.o: stream.c
	$(CC) $(CFLAGS) -c stream.c -o stream.o
clean:
	rm -f stream_f.exe stream_c.exe *.o ../libperf/myperf.a ../libperf/myperf.o

# an example of a more complex build line for the Intel icc compiler
stream.icc: stream.c
	icc -O3 -xCORE-AVX2 -ffreestanding -qopenmp -DSTREAM_ARRAY_SIZE=80000000 -DNTIMES=20 stream.c -o stream.omp.AVX2.80M.20x.icc
