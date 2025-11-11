#include <iostream>
#include <sstream>
#include <cstdlib>
#include <chrono>
#include <omp.h> //For OpenMP

// create an array of length size of random numbers
// returns a pointer to the array
// seed: seeds the random number generator
int * randNumArray( const int size, const int seed ) {
srand( seed );
int * array = new int[ size ];
for( int i = 0; i < size; i ++ ) {
array[i] = std::rand() % 1000000;
}
return array;
}

// Partition function for quicksort
int partition(int *array, int low, int high) {
    int pivot = array[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (array[j] <= pivot) {
            i++;
            std::swap(array[i], array[j]);
        }
    }
    std::swap(array[i + 1], array[high]);
    return i + 1;
}

// Serial quicksort for small subarrays
void quickSortSerial(int *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSortSerial(array, low, pi - 1);
        quickSortSerial(array, pi + 1, high);
    }
}

// Parallel quicksort using OpenMP tasks
void quickSortParallel(int *array, int low, int high, int depth, const int max_depth) {
    if (low < high) {
        if (depth >= max_depth || high - low < 1000) { // Threshold for serial execution
            quickSortSerial(array, low, high);
        } else {
            int pi = partition(array, low, high);
            #pragma omp task
            quickSortParallel(array, low, pi - 1, depth + 1, max_depth);
            #pragma omp task
            quickSortParallel(array, pi + 1, high, depth + 1, max_depth);
            #pragma omp taskwait
        }
    }
}

int main( int argc, char** argv ) {
int * array; // the poitner to the array of rands
int size, seed; // values for the size of the array
// and the seed for generating
// random numbers
// check the command line args
if( argc < 3 ){
std::cerr << "usage: "
<< argv[0]
<< " [amount of random nums to generate] [seed value for rand]"<< std::endl;
exit( -1 );
}
// convert cstrings to ints
{
std::stringstream ss1( argv[1] );
ss1 >> size;
}
{
std::stringstream ss1( argv[2] );
ss1 >> seed;
}
// get the random numbers
array = randNumArray( size, seed );
// **************************
// **************************
// **************************
//
// YOUR CODE HERE !!!
//

// Start timing
auto start = std::chrono::high_resolution_clock::now();

// Parallel quicksort with OpenMP
int max_depth = omp_get_max_threads() * 2; // Control parallelism
#pragma omp parallel
{
    #pragma omp single
    quickSortParallel(array, 0, size - 1, 0, max_depth);
}

// Stop timing
auto end = std::chrono::high_resolution_clock::now();
auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

// Print elapsed time to stderr in seconds
std::cerr << "Elapsed time: " << duration.count() / 1000000.0 << " seconds" << std::endl;

// **************************
// **************************
// **************************
// delete the heap memory
delete [] array;
return 0;}
