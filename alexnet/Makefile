# Paths
SUBMODULE_DIR = ../submodule/darknet
NEW_CLASSIFIER = classifier.c
NEW_OBJ = classifier.o
SUBMODULE_EXEC = $(SUBMODULE_DIR)/darknet

# Target output binary
TARGET = darknet

CFLAGS = -Wall -Wno-unused-result -Wno-unknown-pragmas -Wfatal-errors -fPIC -Ofast

LDFLAGS = -lm -pthread -lmyperf -L../../libperf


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

# Build rules
all: $(TARGET)

obj:
	mkdir -p $(SUBMODULE_DIR)/obj
# Compile the new classifier.c in alex/ and place the object in alex/obj
$(NEW_OBJ): $(NEW_CLASSIFIER) | $(OBJDIR)
	$(CC) $(CFLAGS) -I$(SUBMODULE_DIR)/include -I$(SUBMODULE_DIR)/src -I../libperf -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

# Move the new classifier.o to the submodule's object directory
move_classifier: $(NEW_OBJ)
	mv $(NEW_OBJ) $(SUBMODULE_DIR)/obj/$(NEW_OBJ)

# Build the final target using the submodule's Makefile but override classifier.o
$(TARGET):obj move_classifier
	$(MAKE) -C $(SUBMODULE_DIR) \
		CFLAGS="$(CFLAGS)" \
		LDFLAGS="$(LDFLAGS)"
# Clean rule
clean:
	rm -rf $(OBJDIR) $(TARGET)
	$(MAKE) -C $(SUBMODULE_DIR) clean

