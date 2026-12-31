extern void sink(void *);
void f(const char *src) {
    char buf[24];
    char out[24];
    for (int i = 0; i < 24; i++) buf[i] = src[i];
    __builtin_memcpy(out, buf, 24);
    sink(out);
}
int main(void) { char s[24] = {1}; f(s); return 0; }
