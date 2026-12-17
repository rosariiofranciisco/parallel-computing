#!/bin/bash
#
# One task with 4 cores for the OpenMP threads.
# The partition name is cluster-specific: change it to match your system.
#
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --partition=academic
#SBATCH --job-name=integral-openmp
#SBATCH --output=out.txt
#SBATCH --error=error.txt
./integral_openmp
