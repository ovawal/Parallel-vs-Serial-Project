#include <iostream>
#include <sstream>
#include <cstdlib>
#include <chrono>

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

// Serial quicksort
void quickSort(int *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

int main( int argc, char** argv ) {
int * array; // the poitner to the array of rands
int size, seed; // values for the size of the array
// and the seed for generating
// random numbers
// check the command line arguments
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

// Serial quicksort
quickSort(array, 0, size - 1);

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
return 0; }

