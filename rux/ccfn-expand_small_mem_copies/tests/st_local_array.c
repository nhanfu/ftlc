extern void sink(void *);
int main(void) {
    unsigned char a[12] = {1, 2, 3};
    unsigned char b[12];
    __builtin_memcpy(b, a, 12);
    sink(b);
    return b[1];
}
