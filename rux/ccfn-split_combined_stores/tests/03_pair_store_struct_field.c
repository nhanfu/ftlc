typedef unsigned long long u64;
typedef unsigned int u32;
struct S { u32 x[8]; };
struct S s;
volatile u32 va, vb;
volatile int vi;
void put_at(struct S *p, int i, u32 a, u32 b) {
    *(u64 *)&p->x[i] = (u64)a | ((u64)b << 32ull);
}
int main(void) {
    put_at(&s, vi, va, vb);
    return 0;
}
