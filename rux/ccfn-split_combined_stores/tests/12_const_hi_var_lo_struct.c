typedef unsigned long long u64;
typedef unsigned int u32;
struct S { u32 x[8]; };
struct S s;
volatile u32 va;
volatile int vi;
void put(struct S *p, int i, u32 a) {
    *(u64 *)&p->x[i] = (u64)a | (0xdeadbeefull << 32ull);
}
int main(void) {
    put(&s, vi, va);
    return 0;
}
