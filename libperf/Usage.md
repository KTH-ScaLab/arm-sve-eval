# libperf

libperf is  a lightweight profiler library  based on perf to profile the instruction and memory details of selected kernels.  With this profiler, we can collect the hardware counters provided by the ARM PMU in regions of interest (ROI). 
## Usage

This profiler provides a simple API in C/C++:

| Function  | Details |
| ------------- | ------------- |
| configure_measure()   | configure and initialize the counters  |
| start_measure() | enable/resume counting for the hardware events;  |
| stop_measure() | disable/pause counting for the hardware events; |
| print_results() |  print the value of results into the terminal. |

The profiler uses the Linux system call `perf_event_open` to create a special
file descriptor, each recording the measurement from an event. [myperf.c](https://github.com/SPS-Lab/sve-evaluation/blob/main/libperf/myperf.c#L58) will configure the event and list the events collected on Gracec CPU. You can modify 
the `PERF_TYPE_RAW` to be adaptive to other CPU models. 
