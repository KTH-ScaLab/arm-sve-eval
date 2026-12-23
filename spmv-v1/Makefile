SHELL := /bin/bash
CC = gcc

INCLUDES = -I./include -I./../libperf/

# Updated SRCS to point to the src/ folder
SRCS = src/main.c src/conversions.c src/spmv_csr.c src/utils.c src/mmio.c 
OBJS = $(SRCS:.c=.o)

FEATURES_SRCS = src/features.c src/mmio.c src/utils.c
FEATURES_OBJS = $(FEATURES_SRCS:.c=.o)

LIBS = -lm -lmyperf -L../libperf

CFLAGS = -g -Wno-unused-result
OPTS=-Ofast -g
verbose=0
ifeq ($(verbose),1)
	CFLAGS +=-fopt-info-vec-missed -fopt-info-vec
endif
SVE=0
ifeq ($(SVE),1)
  CFLAGS += -march=armv8.5-a+sve -mcpu=neoverse-v2
endif

No_vector=0
ifeq ($(No_vector),1)
OPTS=-Ofast -fno-tree-vectorize -fno-tree-loop-vectorize -fno-tree-slp-vectorize -fopt-info-vec
endif

DEBUG ?= 0
ifeq ($(DEBUG), 1)
  CFLAGS += -DDEBUG
  LIBS += -L/mnt/cheetah/lib -lpapi -lpfm
  INCLUDES += -I/mnt/cheetah/papi/src
endif

ELLR ?= 0
ifeq ($(ELLR), 1)
  CFLAGS += -DELLR
endif

OUT=run

float: CFLAGS += -DFLOAT
float: $(OBJS)
	$(CC) $(CFLAGS) $(OPTS) $(INCLUDES) -o $(OUT)_$@ $(OBJS) $(LIBS)
	rm -f *.o

double: $(OBJS)
	$(CC) $(CFLAGS) $(OPTS) $(INCLUDES) -o $(OUT)_$@ $(OBJS) $(LIBS)
	rm -f *.o

features: $(FEATURES_OBJS)
	$(CC) $(CFLAGS) $(OPTS) $(INCLUDES) -o $(OUT)_$@ $(FEATURES_OBJS) $(LIBS)
	rm -f *.o

dense: CFLAGS += -DDENSE
dense: $(OBJS)
	$(CC) $(CFLAGS) $(OPTS) $(INCLUDES) -o $(OUT)_$@ $(OBJS) $(LIBS)
	rm -f *.o

# Compile object files from the src/ folder
src/%.o: src/%.c
	$(CC) $(CFLAGS) $(OPTS) $(INCLUDES) -c -o $@ $< 

clean:
	-rm -f run_* src/*.o

