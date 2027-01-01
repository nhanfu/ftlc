// The engines and distributions of <random> give the numbers libstdc++ gives.
#include <algorithm>
#include <cstdio>
#include <random>
#include <vector>

int main() {
    std::mt19937 gen(42);
    printf("%lu %lu %lu\n", (unsigned long)gen(), (unsigned long)gen(), (unsigned long)gen.max());
    std::uniform_int_distribution<int> dice(1, 6);
    for (int i = 0; i < 12; i++)
        printf("%d", dice(gen));
    printf("\n");
    std::uniform_int_distribution<> wide(-1000000, 1000000);
    std::uniform_real_distribution<double> real(-1.0, 1.0);
    std::bernoulli_distribution coin(0.3);
    std::normal_distribution<double> bell(10.0, 2.0);
    for (int i = 0; i < 4; i++)
        printf("%d %.12f %d %.12f\n", wide(gen), real(gen), (int)coin(gen), bell(gen));
    std::mt19937_64 big;
    std::uniform_int_distribution<long long> huge(0, 1000000000000LL);
    std::uniform_int_distribution<unsigned long> all;
    printf("%lu %lld %lu\n", (unsigned long)big(), (long long)huge(big), (unsigned long)all(big));
    std::minstd_rand small(7);
    std::default_random_engine plain;
    std::uniform_int_distribution<long long> span(0, 100000000000LL);
    printf("%lu %d %lld %.12f\n", (unsigned long)small(), dice(plain), (long long)span(small), real(plain));
    for (int n : {1, 2, 7, 10}) {
        std::vector<int> v;
        for (int i = 0; i < n; i++)
            v.push_back(i);
        std::shuffle(v.begin(), v.end(), gen);
        for (int x : v)
            printf("%d,", x);
        std::shuffle(v.begin(), v.end(), std::mt19937(n));
        for (int x : v)
            printf("%d;", x);
        printf("\n");
    }
}
