typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[16];
volatile u32 va, vb, vc, vd;
void put(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    *(u64 *)p = (u64)a | ((u64)b << 32ull);
    *(u64 *)(p + 2) = 0x1111ull | ((u64)c << 32ull);
    *(u64 *)(p + 4) = (u64)d | (0x2222ull << 32ull);
}
int main(void) {
    put(buf, va, vb, vc, vd);
    return 0;
}
