typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile u32 va;
void put_neg(u32 *p, u32 a) {
    *(u64 *)p = (u64)a | (0xfedcba9876543210ull & 0xffffffff00000000ull);
}
int main(void) {
    put_neg(buf, va);
    return 0;
}
