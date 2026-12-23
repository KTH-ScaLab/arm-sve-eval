## Runing FP16
change the ```stream.c``` file to re-define STREAM_TYPE. Compiler flag '-DSTREAM_TYPE' does not work.
```
#define STREAM_TYPE __fp16 // float for fp32 and dboule for fp 64
```
Notice the screen print 'size per element = 2' in fp16 case.
## Running armclang
Load armclang comipler
```
export MODULEPATH=$MODULEPATH:/opt/arm/modulefiles
module load acfl/23.10
```
Compiler with ```make CC=armclang No_vector=1```, ```make CC=armclang SVE=1```

## Running GCC
Compiler with ```make CC=gcc No_vector=1```, ```make CC=gcc SVE=1```
