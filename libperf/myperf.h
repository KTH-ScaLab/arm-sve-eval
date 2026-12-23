#ifndef MYPERF
#define MYPERF

#define TOTAL_EVENTS 6


void configure_measure(int fd[],int id[]);
void start_measure(int fd[]);
void stop_measure(int fd[]);
void print_results(int fd[], int id[]);
void close_measure(int fd[]);

#endif
