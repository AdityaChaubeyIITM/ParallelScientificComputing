#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#ifdef _OPENMP
#include<omp.h>
#endif

#define PI 3.14159265358


int main(int argc, char* argv[])
{
  int n;
  int thread_count = 1;
  

  if (argc == 2)
    {
      thread_count = strtol(argv[1], NULL, 10);
    }
  else
    {
      printf("Usage: %s <num_threads> <n>\n", argv[0]);
      return 1;
    }

#ifdef _OPENMP
  omp_set_num_threads(thread_count);
#endif
  int mat1[8][8];
  int m =8;
  for(int i=0; i<m; i++){
    for (int j=0; j<m; j++){
      mat1[i][j] = i*j;
    }
  }
  int mat2[8][8];
  for(int i=0; i<m; i++){
    for (int j=0; j<m; j++){
      mat2[i][j] = i+j;
    }
  }

  int res[8][8];
#pragma omp parallel for
for(int i = 0; i < m; i++) {
  for(int j = 0; j < m; j++) {
    res[i][j] = mat1[i][j] + mat2[i][j];
  }
}

printf("mat1 is \n");
  for(int i = 0; i < m; i ++) {
    for (int j = 0; j < m; j++) {
      printf("%d\t",mat1[i][j]);
    }
    printf("\n");
}
printf("mat2 is \n");
  for(int i = 0; i < m; i ++) {
    for (int j = 0; j < m; j++) {
      printf("%d\t",mat2[i][j]);
    }
    printf("\n");
}
printf("Res is \n");
  for(int i = 0; i < m; i ++) {
    for (int j = 0; j < m; j++) {
      printf("%d\t",res[i][j]);
    }
    printf("\n");
}
  return 0;  
}
