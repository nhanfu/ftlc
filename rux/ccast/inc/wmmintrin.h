#ifndef __FTL_WMMINTRIN_H
#define __FTL_WMMINTRIN_H
#include <emmintrin.h>
#define _mm_clmulepi64_si128(a, b, n) \
  ({ __m128i __r, __s = (a), __t = (b); \
     __asm__ __volatile__("movdqu (%1), %%xmm0\n\tmovdqu (%2), %%xmm1\n\tpclmulqdq %3, %%xmm1, %%xmm0\n\tmovdqu %%xmm0, (%0)" \
                          : : "r"(&__r), "r"(&__s), "r"(&__t), "i"(n) : "memory", "xmm0", "xmm1"); \
     __r; })
#endif
