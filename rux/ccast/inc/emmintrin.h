/* The SSE2 intrinsics the port provides: plain C where that is enough, and inline assembly, whose operands are
   passed by address, for the vector operations. A subset of gcc's header: what is not here does not compile. */
#ifndef __FTL_EMMINTRIN_H
#define __FTL_EMMINTRIN_H

typedef struct { long long __v[2]; } __m128i;
typedef union { __m128i m; unsigned char b[16]; unsigned short w[8]; unsigned int d[4]; unsigned long long q[2]; } __ftl_u128v;

#define _MM_SHUFFLE(z, y, x, w) (((z) << 6) | ((y) << 4) | ((x) << 2) | (w))

#define __FTL_SSE2(name, insn) \
  static __inline__ __m128i name(__m128i __a, __m128i __b) { \
    __m128i __r; \
    __asm__ __volatile__("movdqu (%1), %%xmm0\n\tmovdqu (%2), %%xmm1\n\t" insn " %%xmm1, %%xmm0\n\tmovdqu %%xmm0, (%0)" \
                         : : "r"(&__r), "r"(&__a), "r"(&__b) : "memory", "xmm0", "xmm1"); \
    return __r; \
  }
#define __FTL_SSE_IMM(insn, a, n) \
  ({ __m128i __r, __s = (a); \
     __asm__ __volatile__("movdqu (%1), %%xmm0\n\t" insn " %2, %%xmm0\n\tmovdqu %%xmm0, (%0)" \
                          : : "r"(&__r), "r"(&__s), "i"(n) : "memory", "xmm0"); \
     __r; })
#define __FTL_SSE_IMM2(insn, a, n) \
  ({ __m128i __r, __s = (a); \
     __asm__ __volatile__("movdqu (%1), %%xmm0\n\t" insn " %2, %%xmm0, %%xmm0\n\tmovdqu %%xmm0, (%0)" \
                          : : "r"(&__r), "r"(&__s), "i"(n) : "memory", "xmm0"); \
     __r; })

__FTL_SSE2(_mm_add_epi8, "paddb")
__FTL_SSE2(_mm_add_epi16, "paddw")
__FTL_SSE2(_mm_add_epi32, "paddd")
__FTL_SSE2(_mm_add_epi64, "paddq")
__FTL_SSE2(_mm_sub_epi8, "psubb")
__FTL_SSE2(_mm_sub_epi16, "psubw")
__FTL_SSE2(_mm_sub_epi32, "psubd")
__FTL_SSE2(_mm_sub_epi64, "psubq")
__FTL_SSE2(_mm_and_si128, "pand")
__FTL_SSE2(_mm_andnot_si128, "pandn")
__FTL_SSE2(_mm_or_si128, "por")
__FTL_SSE2(_mm_xor_si128, "pxor")
__FTL_SSE2(_mm_cmpeq_epi8, "pcmpeqb")
__FTL_SSE2(_mm_cmpeq_epi16, "pcmpeqw")
__FTL_SSE2(_mm_cmpeq_epi32, "pcmpeqd")
__FTL_SSE2(_mm_cmpgt_epi8, "pcmpgtb")
__FTL_SSE2(_mm_cmpgt_epi16, "pcmpgtw")
__FTL_SSE2(_mm_cmpgt_epi32, "pcmpgtd")
__FTL_SSE2(_mm_madd_epi16, "pmaddwd")
__FTL_SSE2(_mm_sad_epu8, "psadbw")
__FTL_SSE2(_mm_unpacklo_epi8, "punpcklbw")
__FTL_SSE2(_mm_unpacklo_epi16, "punpcklwd")
__FTL_SSE2(_mm_unpacklo_epi32, "punpckldq")
__FTL_SSE2(_mm_unpacklo_epi64, "punpcklqdq")
__FTL_SSE2(_mm_unpackhi_epi8, "punpckhbw")
__FTL_SSE2(_mm_unpackhi_epi16, "punpckhwd")
__FTL_SSE2(_mm_unpackhi_epi32, "punpckhdq")
__FTL_SSE2(_mm_unpackhi_epi64, "punpckhqdq")
__FTL_SSE2(_mm_mullo_epi16, "pmullw")
__FTL_SSE2(_mm_mul_epu32, "pmuludq")
__FTL_SSE2(_mm_packus_epi16, "packuswb")
__FTL_SSE2(_mm_packs_epi16, "packsswb")
__FTL_SSE2(_mm_min_epu8, "pminub")
__FTL_SSE2(_mm_max_epu8, "pmaxub")
__FTL_SSE2(_mm_avg_epu8, "pavgb")
__FTL_SSE2(_mm_sll_epi16, "psllw")
__FTL_SSE2(_mm_sll_epi32, "pslld")
__FTL_SSE2(_mm_sll_epi64, "psllq")
__FTL_SSE2(_mm_srl_epi16, "psrlw")
__FTL_SSE2(_mm_srl_epi32, "psrld")
__FTL_SSE2(_mm_srl_epi64, "psrlq")
__FTL_SSE2(_mm_sra_epi16, "psraw")
__FTL_SSE2(_mm_sra_epi32, "psrad")

#define _mm_slli_epi16(a, n) __FTL_SSE_IMM("psllw", a, n)
#define _mm_slli_epi32(a, n) __FTL_SSE_IMM("pslld", a, n)
#define _mm_slli_epi64(a, n) __FTL_SSE_IMM("psllq", a, n)
#define _mm_srli_epi16(a, n) __FTL_SSE_IMM("psrlw", a, n)
#define _mm_srli_epi32(a, n) __FTL_SSE_IMM("psrld", a, n)
#define _mm_srli_epi64(a, n) __FTL_SSE_IMM("psrlq", a, n)
#define _mm_srai_epi16(a, n) __FTL_SSE_IMM("psraw", a, n)
#define _mm_srai_epi32(a, n) __FTL_SSE_IMM("psrad", a, n)
#define _mm_slli_si128(a, n) __FTL_SSE_IMM("pslldq", a, n)
#define _mm_srli_si128(a, n) __FTL_SSE_IMM("psrldq", a, n)
#define _mm_bslli_si128(a, n) __FTL_SSE_IMM("pslldq", a, n)
#define _mm_bsrli_si128(a, n) __FTL_SSE_IMM("psrldq", a, n)
#define _mm_shuffle_epi32(a, n) __FTL_SSE_IMM2("pshufd", a, n)
#define _mm_shufflelo_epi16(a, n) __FTL_SSE_IMM2("pshuflw", a, n)
#define _mm_shufflehi_epi16(a, n) __FTL_SSE_IMM2("pshufhw", a, n)

static __inline__ int _mm_movemask_epi8(__m128i __a) {
  int __r;
  __asm__ __volatile__("movdqu (%1), %%xmm0\n\tpmovmskb %%xmm0, %%eax\n\tmovl %%eax, (%0)"
                       : : "r"(&__r), "r"(&__a) : "memory", "rax", "xmm0");
  return __r;
}

static __inline__ __m128i _mm_setzero_si128(void) { __m128i __r; __r.__v[0] = 0; __r.__v[1] = 0; return __r; }
static __inline__ __m128i _mm_loadu_si128(const __m128i *__p) { return *__p; }
static __inline__ __m128i _mm_load_si128(const __m128i *__p) { return *__p; }
static __inline__ void _mm_storeu_si128(__m128i *__p, __m128i __a) { *__p = __a; }
static __inline__ void _mm_store_si128(__m128i *__p, __m128i __a) { *__p = __a; }
static __inline__ __m128i _mm_loadl_epi64(const __m128i *__p) {
  __m128i __r; __r.__v[0] = ((const long long *)__p)[0]; __r.__v[1] = 0; return __r;
}
static __inline__ void _mm_storel_epi64(__m128i *__p, __m128i __a) { ((long long *)__p)[0] = __a.__v[0]; }
static __inline__ __m128i _mm_set_epi64x(long long __e1, long long __e0) {
  __m128i __r; __r.__v[0] = __e0; __r.__v[1] = __e1; return __r;
}
static __inline__ __m128i _mm_set1_epi64x(long long __a) { return _mm_set_epi64x(__a, __a); }
static __inline__ __m128i _mm_set_epi32(int __e3, int __e2, int __e1, int __e0) {
  __ftl_u128v __r; __r.d[0] = __e0; __r.d[1] = __e1; __r.d[2] = __e2; __r.d[3] = __e3; return __r.m;
}
static __inline__ __m128i _mm_setr_epi32(int __e0, int __e1, int __e2, int __e3) {
  return _mm_set_epi32(__e3, __e2, __e1, __e0);
}
static __inline__ __m128i _mm_set1_epi32(int __a) { return _mm_set_epi32(__a, __a, __a, __a); }
static __inline__ __m128i _mm_set1_epi16(short __a) {
  __ftl_u128v __r; int __i; for (__i = 0; __i < 8; __i++) __r.w[__i] = __a; return __r.m;
}
static __inline__ __m128i _mm_set1_epi8(char __a) {
  __ftl_u128v __r; int __i; for (__i = 0; __i < 16; __i++) __r.b[__i] = __a; return __r.m;
}
static __inline__ __m128i _mm_setr_epi8(char __e0, char __e1, char __e2, char __e3, char __e4, char __e5, char __e6,
                                        char __e7, char __e8, char __e9, char __e10, char __e11, char __e12,
                                        char __e13, char __e14, char __e15) {
  __ftl_u128v __r;
  __r.b[0] = __e0; __r.b[1] = __e1; __r.b[2] = __e2; __r.b[3] = __e3; __r.b[4] = __e4; __r.b[5] = __e5;
  __r.b[6] = __e6; __r.b[7] = __e7; __r.b[8] = __e8; __r.b[9] = __e9; __r.b[10] = __e10; __r.b[11] = __e11;
  __r.b[12] = __e12; __r.b[13] = __e13; __r.b[14] = __e14; __r.b[15] = __e15;
  return __r.m;
}
static __inline__ __m128i _mm_cvtsi32_si128(int __a) { return _mm_set_epi32(0, 0, 0, __a); }
static __inline__ __m128i _mm_cvtsi64_si128(long long __a) { return _mm_set_epi64x(0, __a); }
static __inline__ int _mm_cvtsi128_si32(__m128i __a) { return (int)__a.__v[0]; }
static __inline__ long long _mm_cvtsi128_si64(__m128i __a) { return __a.__v[0]; }

#endif
