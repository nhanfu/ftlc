#include <stdio.h>
#include "lz.h"

static unsigned int next_rand(unsigned int *state) {
  unsigned int x = *state;
  x = x * 1103515245u + 12345u;
  *state = x;
  return (x >> 8) & 0x7fffffffu;
}

static int rand_range(unsigned int *state, int range) {
  if (range <= 0) return 0;
  return (int)(next_rand(state) % (unsigned int)range);
}

const char *testdata_kind_name(int kind) {
  if (kind == 0) return "text";
  if (kind == 1) return "random";
  if (kind == 2) return "runs";
  if (kind == 3) return "dna";
  if (kind == 4) return "sparse";
  if (kind == 5) return "mixed";
  if (kind == 6) return "sorted";
  if (kind == 7) return "zeros";
  if (kind == 8) return "alt";
  if (kind == 9) return "far";
  if (kind == 10) return "struct";
  return "unknown";
}

static const char *text_words[32] = {
  "the ", "quick ", "brown ", "fox ", "jumps ", "over ", "a ", "lazy ",
  "dog ", "packed ", "compression ", "dictionary ", "window ", "match ",
  "literal ", "token ", "stream ", "roundtrip ", "checksum ", "buffer ",
  "encoded ", "decoded ", "length ", "distance ", "hash ", "chain ",
  "input ", "output ", "byte ", "bit ", "code ", "test "
};

int testdata_text(unsigned char *buf, int size) {
  unsigned int st = 0x12345u;
  int i = 0;
  while (i < size) {
    int w = rand_range(&st, 32);
    int j = 0;
    while (text_words[w][j] && i < size) {
      buf[i] = (unsigned char)text_words[w][j];
      i++;
      j++;
    }
    if ((i & 31) == 0 && i < size) {
      buf[i] = '\n';
      i++;
    }
  }
  return i;
}

int testdata_random(unsigned char *buf, int size, unsigned int seed) {
  unsigned int st = seed ^ 0x9e3779b9u;
  int i;
  for (i = 0; i < size; i++) {
    buf[i] = (unsigned char)(next_rand(&st) >> 13);
  }
  return size;
}

int testdata_runs(unsigned char *buf, int size, unsigned int seed) {
  unsigned int st = seed + 77u;
  int i = 0;
  int value = 0;
  while (i < size) {
    int run = 1 + rand_range(&st, 70);
    int j = 0;
    while (j < run && i < size) {
      buf[i] = (unsigned char)value;
      i++;
      j++;
    }
    value = value + 1 + rand_range(&st, 5);
    if (value > 255) value = value & 255;
  }
  return i;
}

int testdata_dna(unsigned char *buf, int size, unsigned int seed) {
  static const char bases[4] = { 'A', 'C', 'G', 'T' };
  unsigned int st = seed + 19u;
  int i;
  for (i = 0; i < size; i++) {
    int r = rand_range(&st, 100);
    if (r < 30 && i >= 3) {
      int off = 1 + rand_range(&st, 3);
      if (i - off >= 0) {
        buf[i] = buf[i - off];
        continue;
      }
    }
    buf[i] = (unsigned char)bases[rand_range(&st, 4)];
  }
  return size;
}

int testdata_sparse(unsigned char *buf, int size, unsigned int seed) {
  unsigned int st = seed + 33u;
  int i;
  for (i = 0; i < size; i++) buf[i] = 0;
  int n = size / 40;
  if (n < 4) n = 4;
  for (i = 0; i < n; i++) {
    int p = rand_range(&st, size);
    buf[p] = (unsigned char)(1 + rand_range(&st, 250));
  }
  return size;
}

int testdata_mixed(unsigned char *buf, int size, unsigned int seed) {
  unsigned int st = seed + 101u;
  int i = 0;
  int block = 0;
  while (i < size) {
    int kind = block % 5;
    int len = 40 + rand_range(&st, 180);
    if (i + len > size) len = size - i;
    if (kind == 0) {
      testdata_text(buf + i, len);
    } else if (kind == 1) {
      testdata_runs(buf + i, len, seed + block);
    } else if (kind == 2) {
      testdata_random(buf + i, len, seed + block * 7 + 3);
    } else if (kind == 3) {
      testdata_dna(buf + i, len, seed + block * 13 + 5);
    } else {
      int j;
      for (j = 0; j < len; j++) {
        buf[i + j] = (unsigned char)((j * j + block * 17) & 255);
      }
    }
    i += len;
    block++;
  }
  return size;
}

int testdata_sorted(unsigned char *buf, int size, unsigned int seed) {
  unsigned int st = seed + 7u;
  int i;
  int v = 0;
  for (i = 0; i < size; i++) {
    if (i % 64 == 0) v = rand_range(&st, 8);
    buf[i] = (unsigned char)((v + i / 64) & 255);
  }
  return size;
}

int testdata_zeros(unsigned char *buf, int size, unsigned int seed) {
  int i;
  for (i = 0; i < size; i++) buf[i] = 0;
  if (size > 10) {
    buf[size / 2] = (unsigned char)(seed & 255);
    buf[size / 2 + 1] = 255;
  }
  return size;
}

int testdata_alternating(unsigned char *buf, int size, unsigned int seed) {
  unsigned int st = seed + 211u;
  int i;
  for (i = 0; i < size; i++) {
    if ((i % 7) == 0) {
      buf[i] = (unsigned char)(next_rand(&st) & 255);
    } else if ((i & 1) == 0) {
      buf[i] = 85;
    } else {
      buf[i] = 170;
    }
  }
  return size;
}

int testdata_far_matches(unsigned char *buf, int size, unsigned int seed) {
  int i;
  if (size < 7000) {
    testdata_text(buf, size);
    return size;
  }
  testdata_text(buf, 3600);
  testdata_random(buf + 3600, 400, seed);
  for (i = 0; i < 1200; i++) {
    buf[4000 + i] = buf[200 + i];
  }
  for (i = 5200; i < size; i++) {
    buf[i] = (unsigned char)((i * 13 + (i >> 4)) & 63);
  }
  return size;
}

int testdata_structured(unsigned char *buf, int size, unsigned int seed) {
  unsigned int st = seed + 500u;
  int pos = 0;
  int rec = 0;
  while (pos + 64 <= size) {
    int i;
    buf[pos] = 0x7e;
    buf[pos + 1] = 0x01;
    buf[pos + 2] = (unsigned char)(rec & 255);
    buf[pos + 3] = (unsigned char)((rec >> 8) & 255);
    buf[pos + 4] = 0x55;
    buf[pos + 5] = 0xaa;
    for (i = 6; i < 24; i++) {
      buf[pos + i] = (unsigned char)((i * 9 + rec) & 255);
    }
    for (i = 24; i < 56; i++) {
      if ((i & 3) == 0) {
        buf[pos + i] = (unsigned char)(next_rand(&st) & 255);
      } else {
        buf[pos + i] = (unsigned char)('a' + (i % 13));
      }
    }
    for (i = 56; i < 64; i++) buf[pos + i] = 0;
    pos += 64;
    rec++;
  }
  while (pos < size) {
    buf[pos] = (unsigned char)(pos & 255);
    pos++;
  }
  return size;
}

void testdata_generate(int kind, unsigned char *buf, int size, unsigned int seed) {
  if (kind == 0) testdata_text(buf, size);
  else if (kind == 1) testdata_random(buf, size, seed);
  else if (kind == 2) testdata_runs(buf, size, seed);
  else if (kind == 3) testdata_dna(buf, size, seed);
  else if (kind == 4) testdata_sparse(buf, size, seed);
  else if (kind == 5) testdata_mixed(buf, size, seed);
  else if (kind == 6) testdata_sorted(buf, size, seed);
  else if (kind == 7) testdata_zeros(buf, size, seed);
  else if (kind == 8) testdata_alternating(buf, size, seed);
  else if (kind == 9) testdata_far_matches(buf, size, seed);
  else testdata_structured(buf, size, seed);
}

void testdata_list_vectors(struct LzVector *vecs, int *count) {
  int n = 0;
  vecs[n].name = "text_small";
  vecs[n].kind = 0;
  vecs[n].size = 1500;
  vecs[n].seed = 1;
  n++;
  vecs[n].name = "text_medium";
  vecs[n].kind = 0;
  vecs[n].size = 9000;
  vecs[n].seed = 2;
  n++;
  vecs[n].name = "text_large";
  vecs[n].kind = 0;
  vecs[n].size = 20000;
  vecs[n].seed = 3;
  n++;
  vecs[n].name = "random_1k";
  vecs[n].kind = 1;
  vecs[n].size = 1024;
  vecs[n].seed = 11;
  n++;
  vecs[n].name = "random_8k";
  vecs[n].kind = 1;
  vecs[n].size = 8192;
  vecs[n].seed = 12;
  n++;
  vecs[n].name = "runs_4k";
  vecs[n].kind = 2;
  vecs[n].size = 4096;
  vecs[n].seed = 21;
  n++;
  vecs[n].name = "runs_12k";
  vecs[n].kind = 2;
  vecs[n].size = 12000;
  vecs[n].seed = 22;
  n++;
  vecs[n].name = "dna_5k";
  vecs[n].kind = 3;
  vecs[n].size = 5000;
  vecs[n].seed = 31;
  n++;
  vecs[n].name = "dna_16k";
  vecs[n].kind = 3;
  vecs[n].size = 16000;
  vecs[n].seed = 32;
  n++;
  vecs[n].name = "sparse_4k";
  vecs[n].kind = 4;
  vecs[n].size = 4096;
  vecs[n].seed = 41;
  n++;
  vecs[n].name = "sparse_15k";
  vecs[n].kind = 4;
  vecs[n].size = 15000;
  vecs[n].seed = 42;
  n++;
  vecs[n].name = "mixed_6k";
  vecs[n].kind = 5;
  vecs[n].size = 6000;
  vecs[n].seed = 51;
  n++;
  vecs[n].name = "mixed_18k";
  vecs[n].kind = 5;
  vecs[n].size = 18000;
  vecs[n].seed = 52;
  n++;
  vecs[n].name = "sorted_3k";
  vecs[n].kind = 6;
  vecs[n].size = 3000;
  vecs[n].seed = 61;
  n++;
  vecs[n].name = "sorted_10k";
  vecs[n].kind = 6;
  vecs[n].size = 10000;
  vecs[n].seed = 62;
  n++;
  vecs[n].name = "zeros_2k";
  vecs[n].kind = 7;
  vecs[n].size = 2000;
  vecs[n].seed = 71;
  n++;
  vecs[n].name = "zeros_17k";
  vecs[n].kind = 7;
  vecs[n].size = 17000;
  vecs[n].seed = 72;
  n++;
  vecs[n].name = "alt_5k";
  vecs[n].kind = 8;
  vecs[n].size = 5000;
  vecs[n].seed = 81;
  n++;
  vecs[n].name = "far_9k";
  vecs[n].kind = 9;
  vecs[n].size = 9000;
  vecs[n].seed = 91;
  n++;
  vecs[n].name = "far_14k";
  vecs[n].kind = 9;
  vecs[n].size = 14000;
  vecs[n].seed = 92;
  n++;
  vecs[n].name = "struct_4k";
  vecs[n].kind = 10;
  vecs[n].size = 4096;
  vecs[n].seed = 101;
  n++;
  vecs[n].name = "struct_12k";
  vecs[n].kind = 10;
  vecs[n].size = 12000;
  vecs[n].seed = 102;
  n++;
  *count = n;
}
