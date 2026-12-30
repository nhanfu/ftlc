#include <stdio.h>
#include "lz.h"

void bw_init(struct BitWriter *w, unsigned char *buf, int cap) {
  w->buf = buf;
  w->cap = cap;
  w->len = 0;
  w->acc = 0;
  w->nbits = 0;
  w->overflow = 0;
}

void bw_put_bit(struct BitWriter *w, int bit) {
  if (w->overflow == 1) return;
  w->acc = (w->acc << 1) | (unsigned int)(bit & 1);
  w->nbits++;
  if (w->nbits == 8) {
    if (w->len >= w->cap) {
      w->overflow = 1;
      return;
    }
    w->buf[w->len] = (unsigned char)(w->acc & 255);
    w->len++;
    w->acc = 0;
    w->nbits = 0;
  }
}

void bw_put_bits(struct BitWriter *w, unsigned int value, int count) {
  int i;
  for (i = count - 1; i >= 0; i--) {
    bw_put_bit(w, (int)((value >> i) & 1));
  }
}

void bw_put_byte(struct BitWriter *w, unsigned int value) {
  bw_put_bits(w, value & 255, 8);
}

int bw_finish(struct BitWriter *w) {
  if (w->overflow == 1) return -1;
  if (w->nbits > 0) {
    if (w->len >= w->cap) return -1;
    w->buf[w->len] = (unsigned char)((w->acc << (8 - w->nbits)) & 255);
    w->len++;
    w->acc = 0;
    w->nbits = 0;
  }
  return w->len;
}

void br_init(struct BitReader *r, const unsigned char *buf, int len) {
  r->buf = buf;
  r->len = len;
  r->pos = 0;
  r->acc = 0;
  r->nbits = 0;
  r->error = 0;
}

int br_get_bit(struct BitReader *r) {
  if (r->error == 1) return 0;
  if (r->nbits == 0) {
    if (r->pos >= r->len) {
      r->error = 1;
      return 0;
    }
    r->acc = (unsigned int)r->buf[r->pos];
    r->pos++;
    r->nbits = 8;
  }
  r->nbits--;
  int bit = (int)((r->acc >> r->nbits) & 1);
  return bit;
}

unsigned int br_get_bits(struct BitReader *r, int count) {
  unsigned int v = 0;
  int i;
  for (i = 0; i < count; i++) {
    v = (v << 1) | (unsigned int)br_get_bit(r);
  }
  return v;
}

int br_get_byte(struct BitReader *r) {
  return (int)br_get_bits(r, 8);
}

int br_bits_left(struct BitReader *r) {
  if (r->error == 1) return 0;
  int bytes = r->len - r->pos;
  return bytes * 8 + r->nbits;
}

int br_align_byte(struct BitReader *r) {
  if (r->error == 1) return -1;
  int dropped = r->nbits & 7;
  r->nbits = r->nbits - dropped;
  if (r->nbits < 0) r->nbits = 0;
  return dropped;
}

void lz_print_hex_prefix(const unsigned char *data, int n, int limit) {
  int m = n;
  if (m > limit) m = limit;
  int i;
  for (i = 0; i < m; i++) {
    unsigned int b = (unsigned int)data[i];
    printf("%02x", b);
  }
  if (n > limit) printf("...");
  printf("\n");
}

int lz_bytes_equal(const unsigned char *a, const unsigned char *b, int n) {
  int i;
  for (i = 0; i < n; i++) {
    if (a[i] != b[i]) return 0;
  }
  return 1;
}

unsigned int lz_adler32(const unsigned char *data, int n) {
  unsigned int a = 1;
  unsigned int b = 0;
  int i;
  for (i = 0; i < n; i++) {
    a = (a + (unsigned int)data[i]) % 65521;
    b = (b + a) % 65521;
  }
  return (b << 16) | a;
}

unsigned int lz_fnv1a(const unsigned char *data, int n) {
  unsigned int h = 2166136261u;
  int i;
  for (i = 0; i < n; i++) {
    h = h ^ (unsigned int)data[i];
    h = h * 16777619u;
  }
  return h;
}

int lz_expected_header_size(int original_len) {
  return LZ_HEADER_SIZE + original_len;
}

void lz_stats_init(struct LzStats *st) {
  st->literals = 0;
  st->matches = 0;
  st->match_bytes = 0;
  st->max_match = 0;
  st->max_distance = 0;
  st->short_matches = 0;
  st->long_matches = 0;
  st->total_tokens = 0;
  st->bit_count = 0;
}

void lz_stats_add_literal(struct LzStats *st) {
  st->literals++;
  st->total_tokens++;
  st->bit_count += 9;
}

void lz_stats_add_match(struct LzStats *st, int len, int dist) {
  st->matches++;
  st->match_bytes += len;
  st->total_tokens++;
  if (len > st->max_match) st->max_match = len;
  if (dist > st->max_distance) st->max_distance = dist;
  if (len <= 8) st->short_matches++;
  if (len >= 32) st->long_matches++;
  st->bit_count += 21;
}

void lz_stats_print(struct LzStats *st, const char *label) {
  printf("%s tokens=%d literals=%d matches=%d match_bytes=%d\n",
         label, st->total_tokens, st->literals, st->matches, st->match_bytes);
  printf("%s max_match=%d max_distance=%d short=%d long=%d bits=%ld\n",
         label, st->max_match, st->max_distance,
         st->short_matches, st->long_matches, st->bit_count);
}
