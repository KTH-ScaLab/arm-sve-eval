#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "mmio.h"
#include <math.h>
#include <libgen.h>
#include "spmv_csr.h"
#include "utils.h"
#include "config.h"
#include "myperf.h"
#include "conversions.h"
#define OUTER_MAX 1  

#define MYTYPE float

int main(int argc, char* argv[])
{
  int ret_code, r, c, k;
  MM_typecode matcode;
  FILE *f, *g;
  int M, N, entries, anz, i, j, *row, *col, *row_ptr, *colind, *offset, *indices, num_diags, stride, num_cols;
  MYTYPE *x, *y, *val, *dia_data, *ell_data, *coo_val;
  double v;
  clock_t start, stop;
  double exec_arr[OUTER_MAX];
  double sum = 0, mean = 0, sd, variance = 0;
  int inner, inner_max = 1000000;
  
  int fd[TOTAL_EVENTS];                                                     
  int id[TOTAL_EVENTS];                                                    
  configure_measure(fd,id);
  
  #ifndef DENSE
  if(argc < 2){
    fprintf(stderr, "Usage: %s [martix-market-filename]\n", argv[0]);
      exit(1);
  }
  else{
    if((f = fopen(argv[1], "r")) == NULL)
      exit(1);
  }
  #endif
 
  #ifndef DENSE
  anz = count_nnz(f);
  rewind(f);

  if (mm_read_banner(f, &matcode) != 0)
  {
    fprintf(stderr, "Could not process Matrix Market banner.\n");
    exit(1);
  }
  if ((ret_code = mm_read_mtx_crd_size(f, &M, &N, &entries)) !=0)
      exit(1);
  
  if(M > N) 
    N = M;
  else
    M = N;
  #endif

  #ifdef DENSE
  N = 1000;
  anz = 1000000;
  #endif

  start = clock();
  row = (int*)malloc(anz * sizeof(int));
  if(row == NULL){
    fprintf(stderr, "couldn't allocate row using malloc");
    exit(1);
  }
  col = (int*)malloc(anz * sizeof(int));
  if(col == NULL){
    fprintf(stderr, "couldn't allocate col using malloc");
    exit(1);
  }
  coo_val = (MYTYPE*)malloc(anz * sizeof(MYTYPE));
  if(coo_val == NULL){
    fprintf(stderr, "couldn't allocate val using malloc");
    exit(1);
  }
  row_ptr = (int*)calloc(N+1, sizeof(int));
  if(row_ptr == NULL){
    fprintf(stderr, "couldn't allocate row_ptr using malloc");
    exit(1);
  }
  colind = (int*)malloc(anz * sizeof(int));
  if(colind == NULL){
    fprintf(stderr, "couldn't allocate colind using malloc");
    exit(1);
  }
  val = (MYTYPE*)malloc(anz * sizeof(MYTYPE));
  if(val == NULL){
    fprintf(stderr, "couldn't allocate val using malloc");
    exit(1);
  }
  x=(MYTYPE*) malloc( sizeof(MYTYPE)*N );
  if(x == NULL){
    fprintf(stderr, "couldn't allocate x using malloc");
    exit(1);
  }
  init_arr(N,x);
  y=(MYTYPE*) calloc(N, sizeof(MYTYPE));
  if(y == NULL){
    fprintf(stderr, "couldn't allocate y using calloc");
    exit(1);
  }

  #ifdef DENSE
  for(i = 0; i < N; i++){
    for(j = 0; j < N; j++){
      row[i*N+j] = i;
      col[i*N+j] = j; 
      coo_val[i*N+j] = 1.0;
    }
  }
  #endif
  
  #ifndef DENSE
  k = 0;
  if(mm_is_symmetric(matcode)){
    if(!mm_is_pattern(matcode)){
      for (i=0; i<entries; i++){
        fscanf(f, "%d %d %lf\n", &r, &c, &v);
        if( v < 0 || v > 0){
          row[k] = r - 1;
          col[k]= c - 1;
          coo_val[k] = v;
          if(fpclassify(coo_val[k]) == FP_NAN){
            fprintf(stderr,"bad value : nan\n");
            exit(1);
          }
          if(fpclassify(coo_val[k]) == FP_INFINITE){
            fprintf(stderr,"bad value : infinite\n");
            exit(1);
          }
          if(fpclassify(coo_val[k]) == FP_SUBNORMAL){
            fprintf(stderr,"bad value : subnormal\n");
            coo_val[k] = 0.0;
          }
          if(r == c){
            k++;
          }
          else{
            row[k+1] = col[k]; 
            col[k+1] = row[k];
            coo_val[k+1] = v;
            if(fpclassify(coo_val[k+1]) == FP_SUBNORMAL){
              fprintf(stderr,"bad value : subnormal\n");
              coo_val[k+1] = 0.0;
            }
            k = k + 2;
          }
        }
      }
    }
    else{
      for (i=0; i<entries; i++){
        fscanf(f, "%d %d\n", &r, &c);
        row[k] = r - 1;
        col[k]= c - 1;
        coo_val[k] = 1.0;
        if(r == c){
          k++;
        }
        else{
          row[k+1] = col[k]; 
          col[k+1] = row[k];
          coo_val[k+1] = 1.0;
          k = k + 2;
        }
      }
    }
  }
  else {
    if(!mm_is_pattern(matcode)){
      for (i=0; i<entries; i++){
        fscanf(f, "%d %d %lf\n", &r, &c, &v);
        if( v < 0 || v > 0){
          row[k] = r - 1;
          col[k]= c - 1;
          coo_val[k] = v;
          if(fpclassify(coo_val[k]) == FP_NAN){
            fprintf(stderr,"bad value : nan\n");
            exit(1);
          }
          if(fpclassify(coo_val[k]) == FP_INFINITE){
            fprintf(stderr,"bad value : infinite\n");
            exit(1);
          }
          if(fpclassify(coo_val[k]) == FP_SUBNORMAL){
            fprintf(stderr,"bad value : subnormal\n");
            coo_val[k] = 0.0;
          }
          k++;
        }
      }
    }
    else {
      for (i=0; i<entries; i++){
        fscanf(f, "%d %d\n", &r, &c);
        row[i] = r - 1;
        col[i]= c - 1;
        coo_val[i] = 1.0;
      }
    }
  }

  quickSort(row, col, coo_val, 0, anz-1);
  #endif

  if(anz > 1000000) inner_max = 1;
  else if (anz > 100000) inner_max = 500;
  else if (anz > 50000) inner_max = 1000;
  else if (anz > 20000) inner_max = 5000;
  else if(anz > 5000) inner_max = 10000;
  else if(anz > 500) inner_max = 100000;
  

  if(!string_compare(argv[2], "csr")){
    coo_csr(anz, N, row, col, coo_val, row_ptr, colind, val);
    #ifdef DEBUG
    if ((ret = PAPI_start(event_set)) != PAPI_OK) {
      fprintf(stderr, "PAPI failed to start counters: %s\n", PAPI_strerror(ret));
      exit(1);
    }
    #endif
    for (i=0; i<OUTER_MAX; i++){
      zero_arr(N, y);
      start = clock();
      start_measure(fd);
      for(inner = 0; inner < inner_max; inner++)
        spmv_csr(row_ptr, colind, val, N, x, y);
      stop_measure(fd);
      stop = clock();
      //exec_arr[i] = 1.0/1000000 * 2 * anz * inner_max / ((double)(stop - start)/ CLOCKS_PER_SEC); 
      //sum += (double)(stop - start);
    }
    printf("non-zero value: %d ;\n",anz);
    printf("iteration: %d \n",inner_max);
    printf("computation kernel execuation time: %f s\n",((double)(stop - start)/ CLOCKS_PER_SEC));

  }


  #ifndef DENSE
  if (f !=stdin) 
    fclose(f);
  #endif
  print_results(fd,id);
  close_measure(fd);
  free(x);
  free(y);
  free(row_ptr);
  free(row);
  free(col);
  free(coo_val);
  free(colind);
  free(val);

  return 0;
}

