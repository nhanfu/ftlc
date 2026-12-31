#include <stddef.h>
#include <stdint.h>

int f(int n, unsigned u, unsigned char c, unsigned short s, signed char sc, short sh, long l, size_t z, uint32_t w) {
  int r = 0;
  if (n < u) r++;
  if (u > n) r++;
  if (n < sizeof(int)) r++;
  if (l == z) r++;
  if (c >= 0) r++;
  if (u < 0) r++;
  if (c > 300) r++;
  if (c == 256) r++;
  if (s < 70000) r++;
  if (sc > 127) r++;
  if (sh >= -32768) r++;
  if (sh == 40000) r++;
  if (w < 0) r++;
  if (z >= 0) r++;
  if (0 > u) r++;
  if (u >= 0 && u < 10) r++;
  for (int i = 0; i < n; i++) r++;
  for (int i = 0; i < u; i++) r++;
  for (int i = 0; i < 10u; i++) r++;
  for (unsigned i = 10; i >= 0; i--) r++;
  for (size_t j = n - 1; j >= 0; --j) r++;
  if (n + 1 < u) r++;
  if (-1 < u) r++;
  return r;
}
