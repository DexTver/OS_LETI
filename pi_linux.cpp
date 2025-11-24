#include <iostream>
#include <iomanip>
#include <cstdint>
#include <omp.h>

constexpr long long N = 10000000;
constexpr long long BLOCK_SIZE = 3312290;


struct Result {
    long double pi;
    std::uint64_t ns;
};


Result compute_pi(int threads) {
    long double sum = 0.0L;

    const double t0 = omp_get_wtime();

    #pragma omp parallel for num_threads(threads) schedule(dynamic, BLOCK_SIZE) reduction(+:sum)
    for (long long i = 0; i < N; ++i) {
        long double x = (static_cast<long double>(i) + 0.5L) / N;
        sum += 4.0L / (1.0L + x * x);
    }

    const double t1 = omp_get_wtime();
    auto ns = static_cast<std::uint64_t>((t1 - t0) * 1e9);

    long double pi = sum / static_cast<long double>(N);
    return {pi, ns};
}

int main() {
    std::cout << std::fixed << std::setprecision(15);
    std::cout << "Threads\tpi\t\t\tTime, ns\n";

    for (int threads: {1, 2, 4, 8, 12, 16}) {
        auto res = compute_pi(threads);
        std::cout << threads << '\t' << static_cast<double>(res.pi) << '\t' << res.ns << '\n';
    }
    return 0;
}
