#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#ifdef _OPENMP
#include<omp.h>
#endif

#define PI 3.14159265358

double func(double x)
{
  return (1.0 + sin(x));
}


int main(int argc, char* argv[])
{
  double a, b, h, final_result;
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

  a = 0.0;
  b = PI;
  final_result = 0.0;
  h = (b-a)/n;
  /*Result by Trapizoidal*/
  final_result = (func(a) + func(b))/2.0;

#pragma omp parallel for reduction(+: final_result)
  for(int i = 1; i<= n-1; ++i)
    final_result += func(a+i*h);
  
  final_result = final_result*h;

  printf("\n The area under the curve by Trapizoidal for %d threads and %d sections is %lf \n\n",thread_count,n ,final_result);
  double Error;
  Error = final_result-5.1415926536;
  printf("Error = %f \n",Error);

/*Trying Simpson*/
  final_result = 0.0;
  final_result += func(a)+func(b);

#pragma omp parallel for reduction(+: final_result)
  for(int i =1; i<=n-1; i++){
    if(i%2){
      final_result+=func(a+i*h)*4;
    }
    else{
      final_result+=func(a+i*h)*2;
    }
  }
  final_result = final_result*h;
  final_result = final_result/3;
  printf("\n The area under the curve by Simpson for %d threads and %d sections is %lf \n\n",thread_count,n ,final_result);
  Error = final_result-5.1415926536;
  printf("Error = %f \n",Error);

  return 0;  
}
