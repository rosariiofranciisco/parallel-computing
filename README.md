# Parallel Computing

Implementations of parallel numerical algorithms in C++ (MPI and OpenMP) with performance
measurements on a Slurm cluster. Each project has its own folder with source code, build files,
raw results, figures and a technical report.

## Projects

| Project | Technology | Summary |
|---------|------------|---------|
| [integral-mpi](integral-mpi) | MPI | Trapezoid-rule integration of 4/(1+x²) with a main process and workers, speedup for N = 10³, 10⁶, 10⁸ and up to 12 processes |
| [integral-openmp](integral-openmp) | OpenMP | The same integral with threads, two ways of combining partial sums (critical section, reduction), speedup and efficiency for 1–4 threads |

## integral-mpi

The integral of 4/(1+x²) over [0, 1] equals π. It is computed with the trapezoid rule. Process 0
computes the integral sequentially, splits the N segments into p parts (also when N is not divisible
by p), and sends the boundaries of the parts to the other processes with `MPI_Send`. Every process
integrates its part, and process 0 receives the partial integrals and adds them.

### Results

Measured on 3 cluster nodes with 4 processes each (best of 5 runs after a warm-up run):

| Processes p | S, N = 10³ | S, N = 10⁶ | S, N = 10⁸ |
|:---:|:---:|:---:|:---:|
| 1 | 1.000 | 1.000 | 1.000 |
| 2 | 1.014 | 1.999 | 2.000 |
| 3 | 1.914 | 2.996 | 2.997 |
| 4 | 1.876 | 3.990 | 3.997 |
| 5 | 0.057 | 4.542 | 4.999 |
| 6 | 0.044 | 5.257 | 5.988 |
| 7 | 0.044 | 5.976 | 6.992 |
| 8 | 0.037 | 4.098 | 7.979 |
| 12 | 0.030 | 8.800 | 11.948 |

![Speedup](integral-mpi/figures/speedup.png)

![Efficiency](integral-mpi/figures/efficiency.png)

For N = 10⁸ the speedup is almost ideal up to 12 processes. For smaller N the cost of communication
limits it: it is roughly 0.2–0.35 ms regardless of N and appears when more than 4 processes are used,
and for N = 10³ it makes the parallel program much slower than the sequential one. One measurement
(N = 10⁶, p = 8) is an outlier that was not explained. The full analysis, including its limitations,
is in [integral-mpi/report.pdf](integral-mpi/report.pdf).

### Build and run

```
cd integral-mpi
make
echo 1000 | mpirun -np 4 ./integral_mpi
```

`make` uses `mpiCC`; if your system provides only `mpicxx`, run `make MPICXX=mpicxx`.
The number of segments N is read from standard input. On a Slurm cluster the full benchmark
(N = 10³, 10⁶, 10⁸ and p = 1–8, 12) is submitted with:

```
sbatch run_slurm.sh
```

The partition name and the comment in `run_slurm.sh` are cluster-specific; adjust them for your system.
To redraw the figures: `pip install -r requirements.txt` and `python plot.py results/results.txt`.

## integral-openmp

The same integral computed with N = 10⁶ segments and OpenMP threads. The loop over the segments
is divided among the threads, and the partial sums are combined in two ways:

- **critical section**: each thread accumulates a private partial sum and adds it to a shared
  variable inside `#pragma omp critical` (once per thread);
- **reduction**: `reduction(+:sum)` lets OpenMP create and combine the private copies.

### Results

Measured on a cluster node with 4 cores (best of 5 runs after a warm-up run, serial time
T₁ = 10.39 ms):

| Threads p | Speedup, critical | Speedup, reduction | Efficiency, critical | Efficiency, reduction |
|:---------:|:-----------------:|:------------------:|:--------------------:|:---------------------:|
| 1 | 1.000 | 1.000 | 1.0000 | 0.9999 |
| 2 | 1.997 | 1.997 | 0.9985 | 0.9987 |
| 3 | 2.996 | 2.996 | 0.9986 | 0.9988 |
| 4 | 3.993 | 3.995 | 0.9982 | 0.9987 |

Both versions return π to the same digits (3.14159265359). The speedup is almost linear because
nearly all of the run time is in the evenly divided loop, and the partial sums are combined only
once per thread. The two versions perform the same within measurement noise (about 0.1 %).

![Speedup](integral-openmp/figures/speedup_side_by_side.png)

![Efficiency](integral-openmp/figures/efficiency_side_by_side.png)

The full analysis is in [integral-openmp/report.pdf](integral-openmp/report.pdf).

### Build and run

```
cd integral-openmp
make
./integral_openmp
```

On a Slurm cluster: `sbatch run_slurm.sh`. The partition name in `run_slurm.sh` is cluster-specific.
Requirements: a C++ compiler with OpenMP support (for example `g++`). To redraw the figures:
`pip install -r requirements.txt` and `python plot.py results/out.txt`.

## Repository layout

```
integral-mpi/
├── integral_mpi.cpp
├── Makefile
├── run_slurm.sh
├── plot.py
├── requirements.txt
├── results/results.txt
├── figures/
└── report.pdf
integral-openmp/
├── integral_openmp.cpp
├── Makefile
├── run_slurm.sh
├── plot.py
├── requirements.txt
├── results/out.txt
├── figures/
└── report.pdf
```

## License

MIT, see [LICENSE](LICENSE).
