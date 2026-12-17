CXX ?= g++
CXXFLAGS ?= -fopenmp

integral_openmp: integral_openmp.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f integral_openmp

.PHONY: clean
