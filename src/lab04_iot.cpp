#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    const size_t N = 30000000;
    std::vector<int> leituras(N);
    for (size_t i = 0; i < N; ++i) leituras[i] = (i * 37) % 256;

    int hist_global[256] = {0};

    #pragma omp parallel default(none) shared(leituras, hist_global, N)
    {
        int hist_local[256] = {0};

        #pragma omp for schedule(static)
        for (size_t i = 0; i < N; ++i)
            hist_local[leituras[i]]++;

        #pragma omp critical
        for (int b = 0; b < 256; ++b)
            hist_global[b] += hist_local[b];
    }

    std::cout << "Contagem no bin 0: " << hist_global[0] << "\n";
    return 0;
}
