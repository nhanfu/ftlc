typedef unsigned long long u64;
typedef unsigned int u32;
volatile u32 va;
u64 cell;
void put(u64 *p, u32 a) {
    *p = (u64)a | (0x7fffffffull << 32ull);
}
int main(void) {
    put(&cell, va);
    return 0;
}
