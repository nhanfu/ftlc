/* The x86 intrinsics the port provides. The 256-bit ones are done as two 128-bit halves, which gives the same
   results without VEX instructions. */
#ifndef __FTL_IMMINTRIN_H
#define __FTL_IMMINTRIN_H
#include <smmintrin.h>
#include <wmmintrin.h>

typedef struct { __m128i __h[2]; } __m256i;

static __inline__ __m256i _mm256_loadu_si256(const __m256i *__p) { return *__p; }
static __inline__ void _mm256_storeu_si256(__m256i *__p, __m256i __a) { *__p = __a; }
static __inline__ __m256i _mm256_xor_si256(__m256i __a, __m256i __b) {
  __m256i __r;
  __r.__h[0] = _mm_xor_si128(__a.__h[0], __b.__h[0]);
  __r.__h[1] = _mm_xor_si128(__a.__h[1], __b.__h[1]);
  return __r;
}
static __inline__ __m256i _mm256_set_epi32(int __e7, int __e6, int __e5, int __e4, int __e3, int __e2, int __e1,
                                           int __e0) {
  __m256i __r;
  __r.__h[0] = _mm_set_epi32(__e3, __e2, __e1, __e0);
  __r.__h[1] = _mm_set_epi32(__e7, __e6, __e5, __e4);
  return __r;
}
static __inline__ __m256i _mm256_broadcastsi128_si256(__m128i __a) {
  __m256i __r; __r.__h[0] = __a; __r.__h[1] = __a; return __r;
}
static __inline__ __m128i _mm256_castsi256_si128(__m256i __a) { return __a.__h[0]; }
#define _mm256_extracti128_si256(a, n) ((a).__h[(n) & 1])
#define _mm256_clmulepi64_epi128(a, b, n) \
  ({ __m256i __x = (a), __y = (b), __z; \
     __z.__h[0] = _mm_clmulepi64_si128(__x.__h[0], __y.__h[0], n); \
     __z.__h[1] = _mm_clmulepi64_si128(__x.__h[1], __y.__h[1], n); \
     __z; })
static __inline__ void _mm256_zeroupper(void) {}

#endif
