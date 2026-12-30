#include <stdio.h>
#include <stdint.h>
#include <limits.h>
int main(void) {
    uint8_t u8 = 250;
    u8 += 10;
    int8_t s8 = 127;
    s8++;
    uint16_t u16 = 0xFFFF;
    u16 *= 3;
    int32_t s32 = INT32_MIN;
    int64_t s64 = INT64_MAX;
    printf("%u %d %u\n", u8, s8, u16);
    printf("%d %lld\n", s32 / -1 == s32, (long long)s64);
    printf("%d %d %u\n", INT_MAX, INT_MIN, UINT_MAX);
    printf("%ld %lu\n", LONG_MIN, ULONG_MAX);
    printf("%lld\n", (long long)(UINT64_C(1) << 40));
    uintptr_t up = (uintptr_t)12345;
    printf("%zu\n", sizeof up);
    printf("%d %d\n", (int)(int8_t)200, (int)(uint8_t)-1);
    return 0;
}
