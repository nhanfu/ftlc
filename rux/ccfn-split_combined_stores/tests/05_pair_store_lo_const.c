typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[8];
volatile u32 vb;
void put_hi(u32 *p, u32 b) {
    *(u64 *)p = 0x9abcdef0ull | ((u64)b << 32ull);
}
int main(void) {
    put_hi(buf, vb);
    return 0;
}
