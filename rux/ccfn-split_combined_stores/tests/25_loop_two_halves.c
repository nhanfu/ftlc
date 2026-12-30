typedef unsigned long long u64;
typedef unsigned int u32;
u32 buf[64], a[32], b[32];
volatile int vn;
void fill(u32 *p, u32 *x, u32 *y, int n) {
    for (int i = 0; i < n; i++) {
        *(u64 *)(p + 2 * i) = (u64)x[i] | ((u64)y[i] << 32ull);
        *(u64 *)(p + 2 * i + 1) = 0x33ull | ((u64)y[i] << 32ull);
    }
}
int main(void) {
    fill(buf, a, b, vn);
    return 0;
}
