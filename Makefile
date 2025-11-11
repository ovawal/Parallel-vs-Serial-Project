# Makefile for Tour d'Algorithms sorting programs

# Compiler and flags
CXX = g++
CXXFLAGS = -O2 -Wall -std=c++11
OPENMP_FLAGS = -fopenmp
PROGRAMS = bbs bbp qss qsp mss msp reference

# Default target: build all programs
all: $(PROGRAMS)

# Serial programs (no OpenMP)
bbs: bbs.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

qss: qss.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

mss: mss.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

reference: reference.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

# Parallel programs (with OpenMP)
bbp: bbp.cpp
	$(CXX) $(CXXFLAGS) $(OPENMP_FLAGS) $< -o $@

qsp: qsp.cpp
	$(CXX) $(CXXFLAGS) $(OPENMP_FLAGS) $< -o $@

msp: msp.cpp
	$(CXX) $(CXXFLAGS) $(OPENMP_FLAGS) $< -o $@

# Generate time for the sortng algorithms using runScript.sh
time: all
	./script.sh

# Generate plots using graphs.py
plots: test
	python3 graphs.py

# Clean up generated files
clean:
	rm -f $(PROGRAMS) timeData.csv *.png

.PHONY: all test plots clean
