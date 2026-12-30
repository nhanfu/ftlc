#include <stdio.h>
int main(void) {
  unsigned long long vals[] = {1ULL, 10ULL, 1000000007ULL, 9999999999999ULL, 18446744073709551615ULL};
  unsigned long long d[] = {3ULL, 7ULL, 1000ULL, 4294967296ULL};
  int i, j;
  for (i = 0; i < 5; i++)
    for (j = 0; j < 4; j++)
      printf("%llu %llu %llu\n", vals[i] / d[j], vals[i] % d[j], vals[i] >> j);
  return 0;
}
