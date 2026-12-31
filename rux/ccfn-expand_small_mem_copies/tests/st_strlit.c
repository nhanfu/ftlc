extern void sink(void *);
int main(void) {
    char d[8];
    __builtin_memcpy(d, "abcdefg", 8);
    sink(d);
    return d[2];
}
