#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <omp.h>

int main() {
    const size_t N = 50000000;
    std::vector<double> tx(N);
    for (size_t i = 0; i < N; ++i) tx[i] = 1500.0 + (i % 10000) * 3.5;

    double soma = 0.0, soma_q = 0.0;
    double v_min = std::numeric_limits<double>::max();
    double v_max = std::numeric_limits<double>::lowest();

    #pragma omp parallel for simd reduction(+:soma, soma_q) reduction(min:v_min) reduction(max:v_max)
    for (size_t i = 0; i < N; ++i) {
        double v = tx[i];
        soma   += v;
        soma_q += v * v;
        if (v < v_min) v_min = v;
        if (v > v_max) v_max = v;
    }

    double media = soma / N;
    double desvio = std::sqrt((soma_q / N) - media * media);
    std::cout << "Media: " << media << " | DP: " << desvio << " | Min: " << v_min << " | Max: " << v_max << "\n";
    return 0;
}
