typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[64], a[32];
volatile int vn;
void fill(u32 *p, u32 *x, int n) {
    for (int i = 0; i < n; i++)
        *(u64 *)(p + 2 * i) = (u64)x[i] | (0x11223344ull << 32ull);
}
int main(void) {
    fill(buf, a, vn);
    return 0;
}
