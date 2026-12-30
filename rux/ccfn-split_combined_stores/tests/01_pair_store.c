typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile u32 va, vb;
void put_pair(u32 *p, u32 a, u32 b) {
    *(u64 *)p = (u64)a | ((u64)b << 32ull);
}
int main(void) {
    put_pair(buf, va, vb);
    return 0;
}
