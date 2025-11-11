#include <chrono>
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <algorithm> // For std::min, std::max, std::swap

class stopwatch {
private:
    std::chrono::high_resolution_clock::time_point start_time;
    std::chrono::high_resolution_clock::time_point stop_time;
public:
    stopwatch() {
        start();
    }
    void start() {
        start_time = std::chrono::high_resolution_clock::now();
    }
    void stop() {
        stop_time = std::chrono::high_resolution_clock::now();
    }
    double getTime() {
        std::chrono::duration<double> duration = stop_time - start_time;
        return duration.count();
    }
};

// create an array of length size of random numbers
// returns a pointer to the array
// seed: seeds the random number generator
int *randNumArray(const int size, const int seed) {
    srand(seed);
    int *array = new int[size];
    for (int i = 0; i < size; i++) {
        array[i] = std::rand() % 1000000;
    }
    return array;
}

// Serial Bubble Sort
void bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (array[j] > array[j + 1]) {
                std::swap(array[j], array[j + 1]);
            }
        }
    }
}

int main(int argc, char **argv) {
    int *array;
    int size, seed;

    // Check command-line arguments
    if (argc != 3) {
        std::cerr << "usage: " << argv[0] << " [amount of random nums to generate] [seed value for rand]" << std::endl;
        exit(-1);
    }

    // Parse arguments
    std::stringstream ss1(argv[1]); ss1 >> size;
    std::stringstream ss2(argv[2]); ss2 >> seed;

    // Generate random array
    array = randNumArray(size, seed);
    // **************************
    // **************************
    // **************************
    //
    // YOUR CODE HERE !!!
    //

    stopwatch S1;
    S1.start();

    // Sort array
    bubbleSort(array, size);

    S1.stop();
    std::cerr << "elapsed time: " << S1.getTime() << " seconds. "<< std::endl;
    // **************************
    // **************************
    // **************************
    // delete the heap memory

    delete[] array;
    return 0;
}
