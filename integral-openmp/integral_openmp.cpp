/*
 * Numerical integration of f(x) = 4 / (1 + x^2) on [0, 1] (the exact value is pi)
 * with the trapezoid rule, N = 10^6 segments, parallelised with OpenMP.
 *
 * Implementations, each timed for p = 1..4 threads:
 *   - sequential baseline
 *   - shared sum updated inside a critical section
 *   - reduction(+:sum)
 *
 * Build: make        Run: ./integral_openmp
 *
 * Lines starting with "RESULT" are machine-readable:
 *   RESULT <method> <p> <T1> <Tp> <speedup>
 */

#include <iostream>
#include <algorithm>
#include <omp.h>

static const int REPS = 5;
static const int N = 1000000;

double f(double x)
{
    return 4.0 / (1.0 + x * x);
}

double sequential(int n)
{
    double h = 1.0 / n;
    double sum = 0.0;

    for (int i = 1; i < n; i++)
        sum += f(i * h);

    return h * ((f(0.0) + f(1.0)) / 2.0 + sum);
}

double parallelCritical(int n, int p)
{
    double h = 1.0 / n;
    double sum = 0.0;
    double local;
    int i;

    omp_set_num_threads(p);

    #pragma omp parallel shared(sum, h, n) private(local, i)
    {
        local = 0.0;

        #pragma omp for
        for (i = 1; i < n; i++)
            local += f(i * h);

        #pragma omp critical
        {
            sum += local;
        }
    }

    return h * ((f(0.0) + f(1.0)) / 2.0 + sum);
}

double parallelReduction(int n, int p)
{
    double h = 1.0 / n;
    double sum = 0.0;
    int i;

    omp_set_num_threads(p);

    #pragma omp parallel shared(h, n) private(i) reduction(+:sum)
    {
        #pragma omp for
        for (i = 1; i < n; i++)
            sum += f(i * h);
    }

    return h * ((f(0.0) + f(1.0)) / 2.0 + sum);
}

double bestTime(double (*func)(int, int), int n, int p, double &I)
{
    double best = 1e30;

    for (int rep = -1; rep < REPS; rep++)
    {
        double t0 = omp_get_wtime();
        I = func(n, p);
        double t = omp_get_wtime() - t0;

        if (rep >= 0) best = std::min(best, t);
    }

    return best;
}

int main()
{
    std::cout.precision(12);

    std::cout << "N = " << N << std::endl;
    std::cout << "Num of processors = " << omp_get_num_procs() << std::endl;

    double I0 = 0.0, T1 = 1e30;

    for (int rep = -1; rep < REPS; rep++)
    {
        double t0 = omp_get_wtime();
        I0 = sequential(N);
        double t = omp_get_wtime() - t0;

        if (rep >= 0) T1 = std::min(T1, t);
    }

    std::cout << "I0 = " << I0 << std::endl;
    std::cout << "T1 = " << T1 << " s" << std::endl;

    for (int p = 1; p <= 4; p++)
    {
        double Ic = 0.0, Ir = 0.0;

        double Tc = bestTime(parallelCritical, N, p, Ic);
        double Tr = bestTime(parallelReduction, N, p, Ir);

        std::cout << "critical  p = " << p << ": I = " << Ic
                  << ", |I - I0| = " << std::abs(Ic - I0)
                  << ", Tp = " << Tc << " s, Sp = " << T1 / Tc << std::endl;
        std::cout << "reduction p = " << p << ": I = " << Ir
                  << ", |I - I0| = " << std::abs(Ir - I0)
                  << ", Tp = " << Tr << " s, Sp = " << T1 / Tr << std::endl;

        std::cout << "RESULT critical "  << p << " " << T1 << " " << Tc << " " << T1 / Tc << std::endl;
        std::cout << "RESULT reduction " << p << " " << T1 << " " << Tr << " " << T1 / Tr << std::endl;
    }

    return 0;
}
