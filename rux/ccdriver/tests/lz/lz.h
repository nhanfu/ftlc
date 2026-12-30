#ifndef LZ_H
#define LZ_H

#define LZ_MAGIC0 76
#define LZ_MAGIC1 90
#define LZ_MAGIC2 49
#define LZ_HEADER_SIZE 9
#define LZ_WINDOW 4096
#define LZ_MIN_MATCH 3
#define LZ_MAX_MATCH 258
#define LZ_HASH_SIZE 4096
#define LZ_MAX_CHAIN 96

struct BitWriter {
  unsigned char *buf;
  int cap;
  int len;
  unsigned int acc;
  int nbits;
  int overflow;
};

struct BitReader {
  const unsigned char *buf;
  int len;
  int pos;
  unsigned int acc;
  int nbits;
  int error;
};

struct LzStats {
  int literals;
  int matches;
  int match_bytes;
  int max_match;
  int max_distance;
  int short_matches;
  int long_matches;
  int total_tokens;
  long bit_count;
};

struct LzVector {
  const char *name;
  int kind;
  int size;
  unsigned int seed;
};

void bw_init(struct BitWriter *w, unsigned char *buf, int cap);
void bw_put_bit(struct BitWriter *w, int bit);
void bw_put_bits(struct BitWriter *w, unsigned int value, int count);
void bw_put_byte(struct BitWriter *w, unsigned int value);
int bw_finish(struct BitWriter *w);
void br_init(struct BitReader *r, const unsigned char *buf, int len);
int br_get_bit(struct BitReader *r);
unsigned int br_get_bits(struct BitReader *r, int count);
int br_get_byte(struct BitReader *r);
int br_bits_left(struct BitReader *r);
int br_align_byte(struct BitReader *r);
void lz_stats_init(struct LzStats *st);
void lz_stats_add_literal(struct LzStats *st);
void lz_stats_add_match(struct LzStats *st, int len, int dist);
void lz_stats_print(struct LzStats *st, const char *label);
unsigned int lz_hash3(const unsigned char *data, int pos, int len);
void lz_hash_insert(unsigned char *data, int pos, int len, int *head, int *prev);
int lz_find_match(unsigned char *data, int pos, int len, int *head, int *prev,
                  int max_chain, int *best_dist);
int lz_compress(const unsigned char *in, int n, unsigned char *out, int cap,
                struct LzStats *stats);
int lz_decompress(const unsigned char *in, int n, unsigned char *out, int cap,
                  struct LzStats *stats);
int lz_analyze(const unsigned char *in, int n, struct LzStats *stats);
unsigned int lz_adler32(const unsigned char *data, int n);
unsigned int lz_fnv1a(const unsigned char *data, int n);
int lz_bytes_equal(const unsigned char *a, const unsigned char *b, int n);
void lz_print_hex_prefix(const unsigned char *data, int n, int limit);
int lz_expected_header_size(int original_len);
int lz_roundtrip(const unsigned char *in, int n, unsigned char *comp, int comp_cap,
                 unsigned char *back, int back_cap, struct LzStats *cstats,
                 struct LzStats *dstats);
void testdata_generate(int kind, unsigned char *buf, int size, unsigned int seed);
int testdata_text(unsigned char *buf, int size);
int testdata_random(unsigned char *buf, int size, unsigned int seed);
int testdata_runs(unsigned char *buf, int size, unsigned int seed);
int testdata_dna(unsigned char *buf, int size, unsigned int seed);
int testdata_sparse(unsigned char *buf, int size, unsigned int seed);
int testdata_mixed(unsigned char *buf, int size, unsigned int seed);
int testdata_sorted(unsigned char *buf, int size, unsigned int seed);
int testdata_zeros(unsigned char *buf, int size, unsigned int seed);
int testdata_alternating(unsigned char *buf, int size, unsigned int seed);
int testdata_far_matches(unsigned char *buf, int size, unsigned int seed);
int testdata_structured(unsigned char *buf, int size, unsigned int seed);
const char *testdata_kind_name(int kind);
void testdata_list_vectors(struct LzVector *vecs, int *count);
int run_compression_vector(struct LzVector *vec, unsigned char *in,
                           unsigned char *comp, int comp_cap,
                           unsigned char *back, int back_cap);
int run_lz_self_checks(void);
int run_lz_boundary_tests(unsigned char *in, unsigned char *comp, int comp_cap,
                          unsigned char *back, int back_cap);
int run_lz_pattern_suite(unsigned char *in, unsigned char *comp, int comp_cap,
                         unsigned char *back, int back_cap, int verbose);

#endif
