extern "C" int puts(const char*);
extern "C" int printf(const char*, ...);
int total;
static const char* const words[4] = {"alpha", "beta", "gamma", "delta"};
using Step = int (*)(int);
int twice(int k) { total += k; return k * 2; }
int thrice(int k) { total -= k; return k * 3; }
Step steps[2] = {twice, thrice};
int last(int k) { return steps[k & 1](k + 1); }
int two(int a, int b) {
    int r = 0;
    switch (a) {
    case 0: r = 7 + b; break;
    case 1: r = b * 9; puts("one"); break;
    case 2: r = b - 4; break;
    case 3: r = b ^ 77; total = 5; break;
    case 4: puts(words[b & 3]); r = 1; break;
    case 5: r = b / 3; break;
    case 7: r = printf("%d %s\n", b, "a \"quoted\"\ttext"); break;
    default: r = -b; break;
    }
    switch (b) {
    case 10: total += r; return 3;
    case 11: puts("eleven"); return 5;
    case 12: return r * r;
    case 13: total ^= r; return 8;
    case 14: return last(r);
    case 15: return r % 11;
    case 16: puts("sixteen"); return r + total;
    default: return r;
    }
}
int jump(int n) {
    static void* const where[] = {&&add, &&sub, &&end};
    int v = n;
add:
    v += 3;
    goto *where[v % 3];
sub:
    v -= 2;
    total += v;
    goto *where[(v + 1) % 3];
end:
    return v;
}
int main(int argc, char**) { return two(argc, argc + 10) + jump(argc) + last(argc); }
