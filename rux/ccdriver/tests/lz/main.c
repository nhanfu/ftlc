#include <stdio.h>
#include <stdlib.h>
#include "lz.h"

static int check_corruption(unsigned char *comp, unsigned char *back, int cap) {
  int ok = 0;
  int total = 0;
  int n = 2000;
  unsigned char *in = back;
  int i;
  for (i = 0; i < n; i++) in[i] = (unsigned char)((i * 7 + (i >> 2)) & 255);
  int clen = lz_compress(in, n, comp, cap, 0);
  if (clen < 0) return 0;
  total++;
  unsigned char saved = comp[0];
  comp[0] = (unsigned char)(saved ^ 1);
  if (lz_decompress(comp, clen, back, 3000, 0) < 0) ok++;
  comp[0] = saved;
  total++;
  if (lz_decompress(comp, 5, back, 3000, 0) < 0) ok++;
  total++;
  if (lz_analyze(comp, 5, 0) < 0) ok++;
  total++;
  if (lz_decompress(comp, clen - 1, back, 3000, 0) < 0) ok++;
  total++;
  if (lz_decompress(comp, clen, back, 10, 0) < 0) ok++;
  total++;
  saved = comp[LZ_HEADER_SIZE - 1];
  comp[LZ_HEADER_SIZE - 1] = 9;
  if (lz_decompress(comp, clen, back, 3000, 0) < 0) ok++;
  comp[LZ_HEADER_SIZE - 1] = saved;
  total++;
  if (lz_roundtrip(in, n, comp, cap, back, 3000, 0, 0) >= 0) ok++;
  printf("corruption checks %d/%d\n", ok, total);
  return ok == total;
}

static int stress_sizes(unsigned char *in, unsigned char *comp, int comp_cap,
                        unsigned char *back, int back_cap) {
  int sizes[6] = { 31, 63, 255, 511, 1023, 3001 };
  int seeds[6] = { 3, 5, 7, 11, 13, 17 };
  int ok = 0;
  int total = 0;
  int s;
  for (s = 0; s < 6; s++) {
    int n = sizes[s];
    testdata_mixed(in, n, (unsigned int)seeds[s]);
    struct LzStats cs;
    struct LzStats ds;
    int clen = lz_roundtrip(in, n, comp, comp_cap, back, back_cap, &cs, &ds);
    total++;
    if (clen >= 0) {
      ok++;
      int saved = clen * 1000 / n;
      printf("stress n=%d seed=%d comp=%d ratio=%d/1000 tokens=%d\n",
             n, seeds[s], clen, saved, cs.total_tokens);
    } else {
      printf("stress FAIL n=%d seed=%d rc=%d\n", n, seeds[s], clen);
    }
  }
  return ok == total;
}

static int header_checks(unsigned char *in, unsigned char *comp, int comp_cap) {
  int n = 128;
  int i;
  for (i = 0; i < n; i++) in[i] = (unsigned char)('A' + (i % 26));
  int clen = lz_compress(in, n, comp, comp_cap, 0);
  if (clen < 0) return 0;
  int ok = 1;
  if (comp[0] != LZ_MAGIC0) ok = 0;
  if (comp[1] != LZ_MAGIC1) ok = 0;
  if (comp[2] != LZ_MAGIC2) ok = 0;
  if (comp[3] != 1) ok = 0;
  int stored = (int)comp[4] | ((int)comp[5] << 8) |
               ((int)comp[6] << 16) | ((int)comp[7] << 24);
  if (stored != n) ok = 0;
  if (clen <= LZ_HEADER_SIZE) ok = 0;
  printf("header magic=%d,%d,%d version=%d stored=%d size=%d ok=%d\n",
         (int)comp[0], (int)comp[1], (int)comp[2], (int)comp[3],
         stored, clen, ok);
  return ok;
}

static int empty_checks(unsigned char *comp, unsigned char *back, int comp_cap) {
  struct LzStats cs;
  struct LzStats ds;
  int clen = lz_roundtrip(back, 0, comp, comp_cap, back, 16, &cs, &ds);
  printf("empty roundtrip comp=%d tokens=%d lit=%d matches=%d\n",
         clen, cs.total_tokens, cs.literals, cs.matches);
  return clen == LZ_HEADER_SIZE;
}

int main(int argc, char **argv) {
  int verbose = 1;
  if (argc > 1) verbose = 1;
  int in_cap = 40960;
  int comp_cap = 65536;
  int back_cap = 40960;
  unsigned char *in = malloc((unsigned long)in_cap);
  unsigned char *comp = malloc((unsigned long)comp_cap);
  unsigned char *back = malloc((unsigned long)back_cap);
  if (in == 0 || comp == 0 || back == 0) {
    printf("allocation failed\n");
    return 90;
  }
  printf("lz suite buffers in=%d comp=%d back=%d verbose=%d\n",
         in_cap, comp_cap, back_cap, verbose);
  int self_ok = run_lz_self_checks();
  int header_ok = header_checks(in, comp, comp_cap);
  int empty_ok = empty_checks(comp, back, comp_cap);
  int boundary_ok = run_lz_boundary_tests(in, comp, comp_cap, back, back_cap);
  int stress_ok = stress_sizes(in, comp, comp_cap, back, back_cap);
  int corrupt_ok = check_corruption(comp, back, comp_cap);
  int pattern_ok = run_lz_pattern_suite(in, comp, comp_cap, back, back_cap, verbose);
  printf("lz summary self=%d header=%d empty=%d boundary=%d stress=%d corrupt=%d patterns=%d\n",
         self_ok, header_ok, empty_ok, boundary_ok, stress_ok, corrupt_ok,
         pattern_ok);
  int good = self_ok + header_ok + empty_ok + boundary_ok + stress_ok +
             corrupt_ok + pattern_ok;
  printf("lz result good=%d of 7\n", good);
  free(in);
  free(comp);
  free(back);
  if (good != 7) return 1;
  return 0;
}
