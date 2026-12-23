CC=gcc
CFLAGS=-I.


.PHONY: clean all


libmyperf.a: myperf.o
	 ar rcs  -o $@ $^ 

myperf.o: myperf.c
	$(CC) -fPIC -c $^ 

clean:
	rm -f *.o *~  *.a
