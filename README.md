How to run the code files:
(1) Update and download
sudo apt update
sudo apt install build - essential

(2)Compile and Run the file
gcc - fopenmp program.c -o hello
./hello

Basic Commands:
#ifdef _OPENMP
	#include <omp.h>
#endif

#pragma omp parallel num_threads(thread_count){func();}
#pragma omp critical{}