include common/OPENMP.defs

##### User configurable options #####

OPTFLAGS    = $(DEFAULT_OPT_FLAGS) 
#description: change above into something that is a decent optimization on you system

#uncomment any of the following flags (and change values) to change defaults

USERFLAGS     =  
#description: parameter to specify optional flags

EXTOBJS      = 
LIBS         =
LIBPATHS     = 
INCLUDEPATHS = 
LIBS += -lmyperf 
LIBPATHS += -L../libperf
INCLUDEPATHS += -I../libperf 
### End User configurable options ###
SVE=0
ifeq ($(SVE),1)
	USERFLAGS += -march=armv8.5-a+sve #-fopt-info-vec
endif

clang=0
No_vector=0



float=0
ifeq ($(float),1)
        USERFLAGS += -DMTYPE=float
endif
ifndef SCRAMBLE
 SCRAMBLE=1
endif
#description: if flag is true, grid indices are scrambled to produce irregular stride

ifndef RESTRICT_KEYWORD
  RESTRICT_KEYWORD=0
endif
#description: the "restrict" keyword can be used on IA platforms to disambiguate  
#             data accessed through pointers (requires -restrict compiler flag)

ifndef MAXTHREADS
  MAXTHREADS=512
endif
#description: default thread limit is 512

ifndef VERBOSE
  VERBOSE=0
endif
#description: default diagnostic style is silent
SVE=0
ifeq ($(SVE),1)
         USERFLAGS += -march=armv8.5-a+sve 
endif

No_vector=0
ifeq ($(No_vector),1)
   ifeq ($(findstring clang,$(CC)),clang)
        USERFLAGS += -march=armv8.5-a+nosimd -fno-vectorize -fno-slp-vectorize
   else
        USERFLAGS += -fno-tree-vectorize -fno-tree-loop-vectorize -fno-tree-slp-vectorize
   endif        
endif
float=0
ifeq ($(float),1)
        USERFLAGS += -DMTYPE=float
endif
VERBOSEFLAG = -DVERBOSE=$(VERBOSE)
RESTRICTFLAG= -DRESTRICT_KEYWORD=$(RESTRICT_KEYWORD)
NTHREADFLAG = -DMAXTHREADS=$(MAXTHREADS)
SCRAMBLEFLAG= -DSCRAMBLE=$(SCRAMBLE)

OPTIONSSTRING="Make options:\n\
OPTION                 MEANING                                  DEFAULT\n\
SCRAMBLE=0/1           regular/irregular sparsity pattern         [1]  \n\
RESTRICT_KEYWORD=0/1   disable/enable restrict keyword (aliasing) [0]  \n\
MAXTHREADS=?           set maximum number of OpenMP threads       [512]\n\
VERBOSE=0/1            omit/include verbose run information       [0]"

TUNEFLAGS   = $(VERBOSEFLAG) $(NTHREADFLAG) $(USERFLAGS) $(SCRAMBLEFLAG) \
              $(RESTRICTFLAG)
PROGRAM     = sparse
OBJS        = $(PROGRAM).o $(COMOBJS)

include common/make.common
