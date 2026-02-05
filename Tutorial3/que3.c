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
  

  if (argc == 3)
    {
      thread_count = strtol(argv[1], NULL, 10);
      n = strtol(argv[2], NULL, 10);
    }
  else
    {
      printf("Usage: %s <num_threads> <n>\n", argv[0]);
      return 1;
    }

#ifdef _OPENMP
  omp_set_num_threads(thread_count);
#endif

printf("\nPrimes are : ");
  int *vec = calloc(n+1, sizeof(int));

  for(int i=2; i*i<=n; i++){
    if(vec[i]==1){
      continue;
    }
    #pragma omp parallel for
    for(int a = i*i; a<n+1; a+=i){
      vec[a]=1;
    }
  }

  for(int i=2; i<n+1; i++){
    if(vec[i]==0){
    printf("%d \t",i);
  }
  }

printf("\n");
  free(vec);
  return 0;  
}
