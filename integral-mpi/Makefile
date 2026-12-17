MPICXX ?= mpiCC
LDLIBS ?= -lrt

integral_mpi: integral_mpi.cpp
	$(MPICXX) $< -o $@ $(LDLIBS)

clean:
	rm -f integral_mpi

.PHONY: clean
