/* x < n dominating x <= n: the second test is decided (signed and unsigned). */
__attribute__((noinline)) int signed_le(int x, int n) {
    int r = 0;
    if (x < n) { r = 1; if (x <= n) r += 2; else r += 4; }
    return r;
}
__attribute__((noinline)) int unsigned_le(unsigned x, unsigned n) {
    int r = 0;
    if (x < n) { r = 1; if (x <= n) r += 2; else r += 4; }
    return r;
}
int main(int argc, char **argv) { return signed_le(argc, 5) * 10 + unsigned_le((unsigned)argc, 7u); }
