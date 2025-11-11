#include <iostream>
#include <sstream>
#include <cstdlib>
#include <vector>   // For std::vector
#include <algorithm> //for std::swap
#include <chrono> // For timing
#include <omp.h> // OpenMP parallelization

// create an array of length size of random numbers
// returns a pointer to the array
// seed: seeds the random number generator
int* randNumArray(const int size, const int seed) {
    srand(seed);
    int* array = new int[size];
    for (int i = 0; i < size; i++) {
        array[i] = std::rand() % 1000000;
    }
    return array;
}

void bubble_sort(std::vector<int>& vec) {
    int n = vec.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (vec[j] > vec[j + 1]) {
                std::swap(vec[j], vec[j + 1]);
            }
        }
    }
}

int main(int argc, char** argv) {
    int* array; // the pointer to the array of rands
    int size, seed; // values for the size of the array and the seed for generating random numbers

    // check the command line args
    if (argc < 3) {
        std::cerr << "usage: " << argv[0] << " [amount of random nums to generate] [seed value for rand]" << std::endl;
        exit(-1);
    }

    // convert cstrings to ints
    {
        std::stringstream ss1(argv[1]);
        ss1 >> size;
    }
    {
        std::stringstream ss1(argv[2]);
        ss1 >> seed;
    }

    // get the random numbers
    array = randNumArray(size, seed);

    // Start timing
    auto start = std::chrono::high_resolution_clock::now();

    // Parallel bucket sort using bubble sort for each bucket

    // Determine number of buckets based on OpenMP max threads
    int num_buckets = omp_get_max_threads() * 4; // More buckets for better load balancing

    // Find the maximum value to determine bucket ranges
    int max_val = 0;
    for (int i = 0; i < size; i++) {
        if (array[i] > max_val) max_val = array[i];
    }
    int range = max_val + 1;

    // Create buckets
    std::vector<std::vector<int>> buckets(num_buckets);

    // Distribute elements into buckets
    for (int i = 0; i < size; i++) {
        int bucket_id = static_cast<long long>(array[i]) * num_buckets / range;
        buckets[bucket_id].push_back(array[i]);
    }

    // Sort each bucket in parallel using bubble sort with OpenMP
#pragma omp parallel for
    for (int i = 0; i < num_buckets; i++) {
        bubble_sort(buckets[i]);
    }

    // Concatenate sorted buckets back into the array
    int idx = 0;
    for (const auto& bucket : buckets) {
        for (int num : bucket) {
            array[idx++] = num;
        }
    }

    // Stop timing
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    // Print elapsed time to stderr in seconds
    std::cerr << "Elapsed time: " << duration.count() / 1000000.0 << " seconds" << std::endl;

    // delete the heap memory
    delete[] array;
    return 0;
}