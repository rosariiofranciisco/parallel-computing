#!/bin/bash
#
# Benchmark: N = 10^3, 10^6, 10^8 and p = 1..8, 12 processes.
# 3 nodes x 4 processes per node = 12 processes available.
# Partition name and comment are cluster-specific: adjust them for your system.
#
#SBATCH --nodes=3
#SBATCH --ntasks-per-node=4
#SBATCH --partition=academic
#SBATCH --job-name=integral-mpi
#SBATCH --comment="MPI calculation"
#SBATCH --output=out.txt
#SBATCH --error=error.txt

set -e

mkdir -p results
printf "%-12s %-5s %-12s %-12s %-12s\n" "N" "p" "T1" "Tp" "Sp" > results/results.txt

for N in 1000 1000000 100000000
do
    for p in 1 2 3 4 5 6 7 8 12
    do
        echo "Running N=$N, p=$p" >&2

        echo "$N" | mpirun -np "$p" ./integral_mpi | \
            awk '/^RESULT / {
                printf "%-12s %-5s %-12s %-12s %-12s\n", $2, $3, $4, $5, $6
            }' >> results/results.txt
    done
done

echo "Completed. Results saved in results/results.txt"
