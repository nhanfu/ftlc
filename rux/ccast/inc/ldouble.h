/* long double for the port: the driver puts this text ahead of a preprocessed unit that uses the type, and ccast
   turns the operators on it into calls of these functions (ccast/expr.rux, "long double"). A value is the x87 80-bit
   format in 16 bytes, as in FTLC's runtime (rt/runtime/x87_bits.c): the 64 mantissa bits, then the sign and exponent
   word. cmp and cmps give 0 equal, 1 greater, 2 less, 3 unordered. */
struct __ftl_ld { _Alignas(16) unsigned long m; unsigned long se; };

struct __ftl_ld __ftl_ld_bits(unsigned long m, unsigned long se);
struct __ftl_ld __ftl_ld_add(struct __ftl_ld a, struct __ftl_ld b);
struct __ftl_ld __ftl_ld_sub(struct __ftl_ld a, struct __ftl_ld b);
struct __ftl_ld __ftl_ld_mul(struct __ftl_ld a, struct __ftl_ld b);
struct __ftl_ld __ftl_ld_div(struct __ftl_ld a, struct __ftl_ld b);
struct __ftl_ld __ftl_ld_neg(struct __ftl_ld a);
int __ftl_ld_cmp(struct __ftl_ld a, struct __ftl_ld b);
int __ftl_ld_cmps(struct __ftl_ld a, struct __ftl_ld b);
struct __ftl_ld __ftl_ld_from_i64(long x);
struct __ftl_ld __ftl_ld_from_u64(unsigned long x);
struct __ftl_ld __ftl_ld_from_f64(double x);
double __ftl_ld_to_f64(struct __ftl_ld a);
float __ftl_ld_to_f32(struct __ftl_ld a);
long __ftl_ld_to_i64(struct __ftl_ld a);
unsigned long __ftl_ld_to_u64(struct __ftl_ld a);
