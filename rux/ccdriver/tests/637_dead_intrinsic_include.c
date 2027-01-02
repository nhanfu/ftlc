// an x86 intrinsic header named in a branch that is not taken is no reason to refuse the unit (zlib's crc32.c)
#include <stdio.h>
#ifdef USE_SIMD
#include <immintrin.h>
#endif
int main(void) { puts("ok"); return 0; }
