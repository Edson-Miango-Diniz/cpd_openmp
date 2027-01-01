#include <iostream>
#include <iomanip>
#include <vector>
#include <omp.h>

double medir_pi(long long N, int p, double& pi_out) {
    const double passo = 1.0 / static_cast<double>(N);
    double soma = 0.0;
    double t0 = omp_get_wtime();

    #pragma omp parallel for simd num_threads(p) reduction(+:soma) schedule(static)
    for (long long i = 0; i < N; ++i) {
        double x = (i + 0.5) * passo;
        soma += 4.0 / (1.0 + x * x);
    }

    double dt = omp_get_wtime() - t0;
    pi_out = passo * soma;
    return dt;
}

int main() {
    const long long N = 200000000LL;
    double T1 = 0.0;
    std::cout << "Threads | Tempo (ms) | Speedup (Sp) | Eficiencia (Ep%)\n";
    for (int p : {1, 2, 4, 8}) {
        double pi = 0.0, Tp = medir_pi(N, p, pi);
        if (p == 1) T1 = Tp;
        double Sp = T1 / Tp, Ep = (Sp / p) * 100.0;
        std::cout << std::setw(7) << p << " | " << std::fixed << std::setprecision(2)
                  << std::setw(10) << Tp * 1000.0 << " | " << std::setw(11) << Sp << "x | "
                  << std::setw(15) << Ep << "%\n";
    }
    return 0;
}
