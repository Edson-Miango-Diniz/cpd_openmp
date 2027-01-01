#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    const int H = 4096, W = 4096;
    std::vector<float> img(H * W, 120.0f), out(H * W, 0.0f);
    float ganho = 1.15f;
    double t0 = omp_get_wtime();

    #pragma omp parallel for default(none) shared(img, out, H, W) firstprivate(ganho) schedule(static)
    for (int y = 1; y < H - 1; ++y) {
        #pragma omp simd
        for (int x = 1; x < W - 1; ++x) {
            float media = (img[(y-1)*W + x] + img[(y+1)*W + x] +
                           img[y*W + (x-1)] + img[y*W + (x+1)] + img[y*W + x]) * 0.2f;
            out[y * W + x] = media * ganho;
        }
    }

    std::cout << "Tempo filtragem: " << (omp_get_wtime() - t0) * 1000.0 << " ms\n";
    return 0;
}
