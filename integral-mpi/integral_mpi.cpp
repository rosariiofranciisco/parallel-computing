/*
 * Numerical integration of f(x) = 4 / (1 + x^2) on [0, 1] (the exact value is pi)
 * with the trapezoid rule, parallelised with MPI.
 *
 * Process 0 reads N from standard input, computes the integral sequentially (I0, time T1),
 * splits the N segments into p contiguous parts and sends the boundaries of each part to the
 * other processes with MPI_Send. Every process integrates its own part; process 0 receives
 * the partial integrals Ii and adds them up to obtain I.
 *
 * Build: make        Run: echo 1000 | mpirun -np 4 ./integral_mpi
 *
 * The last line of the output is machine-readable:
 *   RESULT <N> <p> <T1> <Tp> <speedup>
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <time.h>
#include <mpi.h>

static const int REPS = 5;

double f(double x)
{
    return 4.0 / (1.0 + x * x);
}

static inline double now()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

double localIntegral(int start, int end, int N)
{
    double h = 1.0 / N;
    double localSum = 0.0;

    for (int i = start + 1; i < end; i++)
        localSum += f(i * h);

    return h * ((f(start * h) + f(end * h)) / 2.0 + localSum);
}

double parallelRun(int N, int rank, int p, double &I, std::vector<double> &partials)
{
    MPI_Barrier(MPI_COMM_WORLD);
    double t0 = now();

    int start, end;

    if (rank == 0)
    {
        int q = N / p;
        int r = N % p;

        start = 0;
        end = q + (0 < r ? 1 : 0);

        for (int i = 1; i < p; i++)
        {
            int ps, pe;
            if (i < r) { ps = i * (q + 1);               pe = ps + q + 1; }
            else       { ps = r * (q + 1) + (i - r) * q; pe = ps + q;     }

            MPI_Send(&ps, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
            MPI_Send(&pe, 1, MPI_INT, i, 1, MPI_COMM_WORLD);
        }
    }
    else
    {
        MPI_Recv(&start, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&end,   1, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    double Ii = localIntegral(start, end, N);

    if (rank == 0)
    {
        partials[0] = Ii;
        I = Ii;

        for (int i = 1; i < p; i++)
        {
            MPI_Recv(&partials[i], 1, MPI_DOUBLE, i, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            I += partials[i];
        }
        return now() - t0;
    }

    MPI_Send(&Ii, 1, MPI_DOUBLE, 0, 2, MPI_COMM_WORLD);
    return 0.0;
}

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, p;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    int N = 0;
    if (rank == 0) std::cin >> N;
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    double I0 = 0.0, T1 = 1e30;

    for (int rep = -1; rep < REPS; rep++)
    {
        MPI_Barrier(MPI_COMM_WORLD);
        if (rank == 0)
        {
            double t0 = now();
            I0 = localIntegral(0, N, N);
            double t = now() - t0;
            if (rep >= 0) T1 = std::min(T1, t);
        }
    }

    double I = 0.0, Tp = 1e30;
    std::vector<double> partials(p);

    for (int rep = -1; rep < REPS; rep++)
    {
        double t = parallelRun(N, rank, p, I, partials);
        if (rank == 0 && rep >= 0) Tp = std::min(Tp, t);
    }

    if (rank == 0)
    {
        if (p == 1) Tp = T1;

        std::cout << "N = " << N << std::endl;
        std::cout << "p = " << p << std::endl;
        std::cout << "I0 = " << I0 << std::endl;
        std::cout << "T1 = " << T1 << " s" << std::endl;

        for (int i = 0; i < p; i++)
            std::cout << "Process " << i << ": Ii = " << partials[i] << std::endl;

        std::cout << "I = " << I << std::endl;
        std::cout << "Tp = " << Tp << " s" << std::endl;

        double Sp = T1 / Tp;
        std::cout << "Sp = " << Sp << std::endl;

        std::cout << "RESULT " << N << " " << p << " "
                  << T1 << " " << Tp << " " << Sp << std::endl;
    }

    MPI_Finalize();
    return 0;
}