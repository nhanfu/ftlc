#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lz.h"

unsigned int lz_hash3(const unsigned char *data, int pos, int len) {
  if (pos + 2 >= len) return 0;
  unsigned int h = (unsigned int)data[pos];
  h = h * 31u + (unsigned int)data[pos + 1];
  h = h * 31u + (unsigned int)data[pos + 2];
  return h & (LZ_HASH_SIZE - 1);
}

void lz_hash_insert(unsigned char *data, int pos, int len, int *head, int *prev) {
  if (pos + 2 >= len) return;
  unsigned int h = lz_hash3(data, pos, len);
  prev[pos] = head[h];
  head[h] = pos;
}

int lz_find_match(unsigned char *data, int pos, int len, int *head, int *prev,
                  int max_chain, int *best_dist) {
  int max_len = len - pos;
  if (max_len > LZ_MAX_MATCH) max_len = LZ_MAX_MATCH;
  if (max_len < LZ_MIN_MATCH) {
    *best_dist = 0;
    return 0;
  }
  unsigned int h = lz_hash3(data, pos, len);
  int cand = head[h];
  int best = 0;
  int best_d = 0;
  int chain = 0;
  int limit = pos - LZ_WINDOW;
  while (cand >= 0 && cand > limit && chain < max_chain) {
    if (data[cand + best] == data[pos + best]) {
      int m = 0;
      while (m < max_len && data[cand + m] == data[pos + m]) {
        m++;
      }
      if (m > best) {
        best = m;
        best_d = pos - cand;
        if (best == max_len) break;
      }
    }
    cand = prev[cand];
    chain++;
  }
  if (best >= LZ_MIN_MATCH) {
    *best_dist = best_d;
    return best;
  }
  *best_dist = 0;
  return 0;
}

static void write_header(unsigned char *out, int original_len) {
  out[0] = (unsigned char)LZ_MAGIC0;
  out[1] = (unsigned char)LZ_MAGIC1;
  out[2] = (unsigned char)LZ_MAGIC2;
  out[3] = 1;
  out[4] = (unsigned char)(original_len & 255);
  out[5] = (unsigned char)((original_len >> 8) & 255);
  out[6] = (unsigned char)((original_len >> 16) & 255);
  out[7] = (unsigned char)((original_len >> 24) & 255);
  out[8] = 0;
}

static int read_header(const unsigned char *in, int n, int *original_len) {
  if (n < LZ_HEADER_SIZE) return 0;
  if ((int)in[0] != LZ_MAGIC0) return 0;
  if ((int)in[1] != LZ_MAGIC1) return 0;
  if ((int)in[2] != LZ_MAGIC2) return 0;
  if ((int)in[3] != 1) return 0;
  if ((int)in[8] != 0) return 0;
  int v = (int)in[4];
  v = v | ((int)in[5] << 8);
  v = v | ((int)in[6] << 16);
  v = v | ((int)in[7] << 24);
  if (v < 0) return 0;
  *original_len = v;
  return 1;
}

static int choose_max_chain(int n) {
  if (n < 1024) return 32;
  if (n < 8192) return 64;
  return LZ_MAX_CHAIN;
}

int lz_compress(const unsigned char *in, int n, unsigned char *out, int cap,
                struct LzStats *stats) {
  if (stats != 0) lz_stats_init(stats);
  if (n < 0 || cap < LZ_HEADER_SIZE) return -1;
  write_header(out, n);
  if (n == 0) return LZ_HEADER_SIZE;
  int *head = malloc(LZ_HASH_SIZE * sizeof(int));
  int *prev = malloc((n + 1) * sizeof(int));
  if (head == 0 || prev == 0) {
    free(head);
    free(prev);
    return -1;
  }
  int i;
  for (i = 0; i < LZ_HASH_SIZE; i++) head[i] = -1;
  for (i = 0; i <= n; i++) prev[i] = -1;
  struct BitWriter bw;
  bw_init(&bw, out + LZ_HEADER_SIZE, cap - LZ_HEADER_SIZE);
  int pos = 0;
  int max_chain = choose_max_chain(n);
  while (pos < n) {
    int best_len = 0;
    int best_dist = 0;
    if (pos + LZ_MIN_MATCH <= n) {
      best_len = lz_find_match((unsigned char *)in, pos, n, head, prev,
                               max_chain, &best_dist);
    }
    if (best_len >= LZ_MIN_MATCH) {
      bw_put_bit(&bw, 1);
      bw_put_bits(&bw, (unsigned int)(best_dist - 1), 12);
      bw_put_bits(&bw, (unsigned int)(best_len - LZ_MIN_MATCH), 8);
      if (stats != 0) lz_stats_add_match(stats, best_len, best_dist);
      int k;
      for (k = 0; k < best_len; k++) {
        lz_hash_insert((unsigned char *)in, pos + k, n, head, prev);
      }
      pos += best_len;
    } else {
      bw_put_bit(&bw, 0);
      bw_put_byte(&bw, (unsigned int)in[pos]);
      if (stats != 0) lz_stats_add_literal(stats);
      lz_hash_insert((unsigned char *)in, pos, n, head, prev);
      pos++;
    }
  }
  int bit_len = bw_finish(&bw);
  free(head);
  free(prev);
  if (bit_len < 0) return -1;
  return LZ_HEADER_SIZE + bit_len;
}

int lz_decompress(const unsigned char *in, int n, unsigned char *out, int cap,
                  struct LzStats *stats) {
  if (stats != 0) lz_stats_init(stats);
  int original = 0;
  if (read_header(in, n, &original) == 0) return -1;
  if (original > cap) return -1;
  struct BitReader br;
  br_init(&br, in + LZ_HEADER_SIZE, n - LZ_HEADER_SIZE);
  int pos = 0;
  while (pos < original) {
    if (br.error == 1) return -1;
    int kind = br_get_bit(&br);
    if (kind == 0) {
      int c = br_get_byte(&br);
      if (br.error == 1) return -1;
      out[pos] = (unsigned char)c;
      pos++;
      if (stats != 0) lz_stats_add_literal(stats);
    } else {
      unsigned int d0 = br_get_bits(&br, 12);
      unsigned int l0 = br_get_bits(&br, 8);
      if (br.error == 1) return -1;
      int dist = (int)d0 + 1;
      int mlen = (int)l0 + LZ_MIN_MATCH;
      if (dist <= 0 || dist > pos) return -1;
      if (pos + mlen > original) return -1;
      if (stats != 0) lz_stats_add_match(stats, mlen, dist);
      int k;
      for (k = 0; k < mlen; k++) {
        out[pos + k] = out[pos + k - dist];
      }
      pos += mlen;
    }
  }
  return pos;
}

int lz_analyze(const unsigned char *in, int n, struct LzStats *stats) {
  struct LzStats local;
  struct LzStats *st = stats;
  if (st == 0) st = &local;
  lz_stats_init(st);
  int original = 0;
  if (read_header(in, n, &original) == 0) return -1;
  struct BitReader br;
  br_init(&br, in + LZ_HEADER_SIZE, n - LZ_HEADER_SIZE);
  int pos = 0;
  while (pos < original) {
    if (br.error == 1) return -1;
    int kind = br_get_bit(&br);
    if (kind == 0) {
      br_get_byte(&br);
      if (br.error == 1) return -1;
      lz_stats_add_literal(st);
      pos++;
    } else {
      unsigned int d0 = br_get_bits(&br, 12);
      unsigned int l0 = br_get_bits(&br, 8);
      if (br.error == 1) return -1;
      int dist = (int)d0 + 1;
      int mlen = (int)l0 + LZ_MIN_MATCH;
      if (dist > pos || pos + mlen > original) return -1;
      lz_stats_add_match(st, mlen, dist);
      pos += mlen;
    }
  }
  return pos;
}

int lz_roundtrip(const unsigned char *in, int n, unsigned char *comp, int comp_cap,
                 unsigned char *back, int back_cap, struct LzStats *cstats,
                 struct LzStats *dstats) {
  struct LzStats cs_local;
  struct LzStats ds_local;
  struct LzStats *cs = cstats;
  struct LzStats *ds = dstats;
  if (cs == 0) cs = &cs_local;
  if (ds == 0) ds = &ds_local;
  int clen = lz_compress(in, n, comp, comp_cap, cs);
  if (clen < 0) return -1;
  int dlen = lz_decompress(comp, clen, back, back_cap, ds);
  if (dlen != n) return -2;
  if (lz_bytes_equal(in, back, n) == 0) return -3;
  struct LzStats astats;
  int alen = lz_analyze(comp, clen, &astats);
  if (alen != n) return -4;
  if (astats.total_tokens != cs->total_tokens) return -5;
  if (astats.literals != cs->literals) return -6;
  if (astats.matches != cs->matches) return -7;
  return clen;
}

int run_compression_vector(struct LzVector *vec, unsigned char *in,
                           unsigned char *comp, int comp_cap,
                           unsigned char *back, int back_cap) {
  testdata_generate(vec->kind, in, vec->size, vec->seed);
  unsigned int in_sum = lz_adler32(in, vec->size);
  unsigned int in_hash = lz_fnv1a(in, vec->size);
  struct LzStats cstats;
  struct LzStats dstats;
  int clen = lz_roundtrip(in, vec->size, comp, comp_cap, back, back_cap,
                          &cstats, &dstats);
  if (clen < 0) {
    printf("FAIL %s roundtrip=%d\n", vec->name, clen);
    return 0;
  }
  unsigned int out_sum = lz_adler32(back, vec->size);
  unsigned int out_hash = lz_fnv1a(back, vec->size);
  int ratio_x1000 = 0;
  if (vec->size > 0) {
    ratio_x1000 = (int)((long)clen * 1000L / (long)vec->size);
  }
  printf("vec %-12s kind=%-9s size=%d comp=%d ratio=%d.%03d adler=%08x fnv=%08x\n",
         vec->name, testdata_kind_name(vec->kind), vec->size, clen,
         ratio_x1000 / 1000, ratio_x1000 % 1000, out_sum, out_hash);
  printf("    tokens=%d lit=%d match=%d maxm=%d maxd=%d checks=%d\n",
         cstats.total_tokens, cstats.literals, cstats.matches,
         cstats.max_match, cstats.max_distance,
         (in_sum == out_sum) + (in_hash == out_hash));
  if (in_sum != out_sum || in_hash != out_hash) return 0;
  if (dstats.literals + 0 == -1) return 0;
  return 1;
}

int run_lz_boundary_tests(unsigned char *in, unsigned char *comp, int comp_cap,
                          unsigned char *back, int back_cap) {
  int ok = 0;
  int total = 0;
  int sizes[9] = { 0, 1, 2, 3, 4, 7, 15, 257, 4097 };
  int s;
  for (s = 0; s < 9; s++) {
    int n = sizes[s];
    int i;
    for (i = 0; i < n; i++) {
      in[i] = (unsigned char)((i * 37 + (i >> 3) * 11 + 5) & 255);
    }
    struct LzStats cs;
    struct LzStats ds;
    int clen = lz_roundtrip(in, n, comp, comp_cap, back, back_cap, &cs, &ds);
    total++;
    if (clen >= 0) {
      ok++;
      printf("boundary n=%d comp=%d tokens=%d maxm=%d\n",
             n, clen, cs.total_tokens, cs.max_match);
    } else {
      printf("boundary FAIL n=%d rc=%d\n", n, clen);
    }
  }
  return ok == total;
}

int run_lz_self_checks(void) {
  int ok = 1;
  unsigned char tiny[4];
  tiny[0] = 65;
  tiny[1] = 66;
  tiny[2] = 65;
  tiny[3] = 66;
  if (lz_adler32(tiny, 4) == 0) ok = 0;
  if (lz_fnv1a(tiny, 4) == 0) ok = 0;
  if (lz_hash3(tiny, 0, 4) == lz_hash3(tiny, 1, 4)) ok = 0;
  if (lz_bytes_equal(tiny, tiny, 4) != 1) ok = 0;
  unsigned char small[4];
  small[0] = 1;
  small[1] = 2;
  small[2] = 3;
  small[3] = 4;
  if (lz_bytes_equal(tiny, small, 4) != 0) ok = 0;
  if (lz_bytes_equal(tiny, small, 0) != 1) ok = 0;
  struct BitWriter bw;
  unsigned char buf[8];
  bw_init(&bw, buf, 8);
  bw_put_bits(&bw, 5, 3);
  bw_put_bits(&bw, 42, 8);
  bw_put_bits(&bw, 7, 5);
  int blen = bw_finish(&bw);
  if (blen != 2) ok = 0;
  struct BitReader br;
  br_init(&br, buf, blen);
  if ((int)br_get_bits(&br, 3) != 5) ok = 0;
  if ((int)br_get_bits(&br, 8) != 42) ok = 0;
  if ((int)br_get_bits(&br, 5) != 7) ok = 0;
  if (br.error == 1) ok = 0;
  int bits = br_bits_left(&br);
  if (bits != 0) ok = 0;
  struct BitWriter ow;
  bw_init(&ow, buf, 1);
  bw_put_byte(&ow, 1);
  bw_put_bit(&ow, 1);
  if (bw_finish(&ow) != -1) ok = 0;
  printf("self checks: %s\n", ok ? "ok" : "FAIL");
  return ok;
}

int run_lz_pattern_suite(unsigned char *in, unsigned char *comp, int comp_cap,
                         unsigned char *back, int back_cap, int verbose) {
  struct LzVector vecs[24];
  int nvec = 0;
  testdata_list_vectors(vecs, &nvec);
  int ok = 0;
  int i;
  for (i = 0; i < nvec; i++) {
    int rc = run_compression_vector(&vecs[i], in, comp, comp_cap, back, back_cap);
    ok += rc;
  }
  int all = 0;
  if (ok == nvec) all = 1;
  if (verbose == 1) {
    int b = run_lz_self_checks();
    if (b == 0) all = 0;
  }
  return all;
}
