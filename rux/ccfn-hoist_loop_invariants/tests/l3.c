unsigned h(unsigned x, unsigned k, unsigned n) {
    unsigned acc = 0;
    unsigned i = 0;
    while (i < n) {
        acc += (x << 3) ^ k;
        i++;
    }
    return acc;
}
int main(void) { return (int)h(1, 2, 3); }
