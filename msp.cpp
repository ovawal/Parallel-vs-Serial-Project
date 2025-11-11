#include <iostream>
#include <sstream>
#include <cstdlib>
#include <chrono>
#include <omp.h> // Added for OpenMP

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

// Merge function to merge two sorted halves
void merge(int *array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    int *L = new int[n1];
    int *R = new int[n2];
    
    for (int i = 0; i < n1; i++)
        L[i] = array[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = array[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            array[k] = L[i];
            i++;
        } else {
            array[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        array[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        array[k] = R[j];
        j++;
        k++;
    }
    
    delete[] L;
    delete[] R;
}

// Merge sort with OpenMP parallel tasks
void mergeSort(int *array, int left, int right) {
    if (left < right) {
        if (right - left < 1000) { // Threshold for serial execution
            int mid = left + (right - left) / 2;
            mergeSort(array, left, mid);
            mergeSort(array, mid + 1, right);
            merge(array, left, mid, right);
        } else {
            int mid = left + (right - left) / 2;
            #pragma omp task
            mergeSort(array, left, mid);
            #pragma omp task
            mergeSort(array, mid + 1, right);
            #pragma omp taskwait
            merge(array, left, mid, right);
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

// Parallel merge sort with OpenMP
#pragma omp parallel
{
    #pragma omp single
    mergeSort(array, 0, size - 1);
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
return 0; // Added explicit return
}
