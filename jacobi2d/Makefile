CC = gcc

# Directories
SRC_DIR = ./src
INC_DIR = ./include
OBJ_DIR = ./obj

CFLAGS =  -I$(INC_DIR) -I../libperf -DMSIZE -DBSIZE -DTITER  -fopenmp -D_POSIX_C_SOURCE=200809L -D_XOPEN_SOURCE=700  -g -O3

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

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# Target executable
TARGET = jacobi_task

# Default target
all: $(TARGET)

# Link the object files to create the executable
$(TARGET): $(OBJ_DIR) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) -lm -lmyperf -L../libperf

# Compile source files into object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@
# Ensure obj directory exists
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

