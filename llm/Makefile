# Parent Makefile
subfolder=llm.c
# Default target
all:
	$(MAKE) -C $(subfolder)

# Explicit target for the subfolder
subfolder:
	$(MAKE) -C $(subfolder)

# Clean both parent and subfolder
clean:
	$(MAKE) -C $(subfolder) clean

