# Parallel Computing

Implementations of parallel numerical algorithms in C++ with performance measurements on a
Slurm cluster. Each project has its own folder with source code, build files, raw results,
figures and a technical report.

## Projects

| Project | Technology | Summary |
|---------|------------|---------|
| [integral-openmp](integral-openmp) | OpenMP | Trapezoid-rule integration of 4/(1+x²), two ways of combining partial sums, speedup and efficiency for 1–4 threads |

## integral-openmp

The integral of 4/(1+x²) over [0, 1] equals π. It is computed with the trapezoid rule using
N = 10⁶ segments. The loop over the segments is divided among the threads, and the partial sums
are combined in two ways:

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

On a Slurm cluster:

```
sbatch run_slurm.sh
```

The partition name in `run_slurm.sh` is cluster-specific; adjust it for your system.
Requirements: a C++ compiler with OpenMP support (for example `g++`). To redraw the figures:
`pip install -r requirements.txt` and `python plot.py results/out.txt`.

## Repository layout

```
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
