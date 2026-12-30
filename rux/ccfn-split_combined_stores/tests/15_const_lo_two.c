typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile u32 vb, vd;
void put2(u32 *p, u32 b, u32 d) {
    *(u64 *)p = 0x55667788ull | ((u64)b << 32ull);
    *(u64 *)(p + 2) = 0x99aabbccull | ((u64)d << 32ull);
}
int main(void) {
    put2(buf, vb, vd);
    return 0;
}
