typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile u32 va, vb, vc, vd;
void put2(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    *(u64 *)p = (u64)a | ((u64)b << 32ull);
    *(u64 *)(p + 2) = (u64)c | ((u64)d << 32ull);
}
int main(void) {
    put2(buf, va, vb, vc, vd);
    return 0;
}
