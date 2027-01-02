#include <stdio.h>
#include <emmintrin.h>
static void show(const char *n, __m128i v){ unsigned long long q[2]; _mm_storeu_si128((__m128i*)q, v); printf("%s %016llx %016llx\n", n, q[0], q[1]); }
int main(void){
  unsigned long long b[4] = { 0x0123456789abcdefULL, 0xfedcba9876543210ULL, 0x80ff7f0100112233ULL, 0x445566778899aabbULL };
  __m128i a = _mm_loadu_si128((const __m128i*)b), c = _mm_loadu_si128((const __m128i*)(b + 2));
#define S(f) show(#f, f(a, c))
  S(_mm_add_epi8); S(_mm_add_epi16); S(_mm_add_epi32); S(_mm_add_epi64); S(_mm_sub_epi32); S(_mm_and_si128);
  S(_mm_or_si128); S(_mm_xor_si128); S(_mm_cmpgt_epi8); S(_mm_madd_epi16); S(_mm_sad_epu8); S(_mm_unpacklo_epi64);
  show("sll", _mm_sll_epi64(a, _mm_cvtsi32_si128(12))); show("slli", _mm_slli_epi32(a, 5));
  show("srli", _mm_srli_si128(a, 4)); show("shuf", _mm_shuffle_epi32(a, _MM_SHUFFLE(1, 0, 3, 2)));
  show("set", _mm_set_epi32(1, 2, 3, 4)); show("set8", _mm_set1_epi8(-3));
  printf("%d %d\n", _mm_cvtsi128_si32(a), _mm_movemask_epi8(a));
  return 0; }
