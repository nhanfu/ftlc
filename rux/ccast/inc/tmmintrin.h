#ifndef __FTL_TMMINTRIN_H
#define __FTL_TMMINTRIN_H
#include <emmintrin.h>
__FTL_SSE2(_mm_shuffle_epi8, "pshufb")
__FTL_SSE2(_mm_maddubs_epi16, "pmaddubsw")
#define _mm_alignr_epi8(a, b, n) \
  ({ __m128i __r, __s = (a), __t = (b); \
     __asm__ __volatile__("movdqu (%1), %%xmm0\n\tmovdqu (%2), %%xmm1\n\tpalignr %3, %%xmm1, %%xmm0\n\tmovdqu %%xmm0, (%0)" \
                          : : "r"(&__r), "r"(&__s), "r"(&__t), "i"(n) : "memory", "xmm0", "xmm1"); \
     __r; })
#endif
