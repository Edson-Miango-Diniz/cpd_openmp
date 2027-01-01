#include <iostream>
#include <omp.h>

bool eh_primo(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

int main() {
    const int LIMITE = 1000000;
    int total_primos = 0;
    double t0 = omp_get_wtime();

    #pragma omp parallel for schedule(dynamic, 64) reduction(+:total_primos)
    for (int i = 2; i <= LIMITE; ++i) {
        if (eh_primo(i)) total_primos++;
    }

    std::cout << "Primos: " << total_primos << " | Tempo: " << (omp_get_wtime() - t0) * 1000.0 << " ms\n";
    return 0;
}
