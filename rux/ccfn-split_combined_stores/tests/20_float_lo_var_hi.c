typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile float vf;
volatile u32 vb;
void put(u32 *p, float f, u32 b) {
    union { float f; u32 u; } c;
    c.f = f;
    *(u64 *)p = (u64)c.u | ((u64)b << 32ull);
}
int main(void) {
    put(buf, vf, vb);
    return 0;
}
