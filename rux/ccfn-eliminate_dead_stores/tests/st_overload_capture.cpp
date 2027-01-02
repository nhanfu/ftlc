/* two overloads: the first keeps nothing, the second keeps the pointer */
static int *keep;
__attribute__((noinline)) static void take(int *p) { *p += 1; }
__attribute__((noinline)) static void take(int *p, int n) { keep = p; *p += n; }
__attribute__((noinline)) static void poke() { (*keep)++; }
int main(int argc, char **) {
    int x = argc;
    take(&x);
    take(&x, 1);
    int s = 0;
    for (int i = 0; i < argc * 10; i++) { s += x; poke(); }
    x = 7;
    poke();
    return s + x;
}
