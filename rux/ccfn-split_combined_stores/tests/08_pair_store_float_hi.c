typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile u32 va;
volatile float vf;
void put_f(u32 *p, u32 a, float f) {
    union { float f; u32 u; } t;
    t.f = f;
    *(u64 *)p = (u64)a | ((u64)t.u << 32ull);
}
int main(void) {
    put_f(buf, va, vf);
    return 0;
}
