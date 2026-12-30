typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile u32 va;
void put_lo(u32 *p, u32 a) {
    *(u64 *)p = (u64)a | (0x12345678ull << 32);
}
int main(void) {
    put_lo(buf, va);
    return 0;
}
