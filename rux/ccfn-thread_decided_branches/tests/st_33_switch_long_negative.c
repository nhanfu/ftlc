// literals have no type in the IR text: the pass must still see a 64-bit switch
// (its width shows only in its cases) and a 64-bit comparison of two literals
int printf(const char*, ...);
int main(int argc, char **argv) {
    switch ((argc, -3LL)) { case -3: printf("wide\n"); break; case 3: printf("three\n"); break; default: printf("default\n"); }
    switch ((argc, -4LL)) { case -5 ... -1: printf("range\n"); break; default: printf("default\n"); }
    switch ((argc, -3)) { case -3: printf("narrow\n"); break; case 3: printf("three\n"); break; default: printf("default\n"); }
    switch ((argc, 3000000000LL)) { case -1294967296: printf("wrong\n"); break; case 3000000000LL: printf("big\n"); break; default: printf("default\n"); }
    long long a = 5000000000LL, b = -1;
    if (a == 705032704) printf("bad\n"); else printf("good\n");
    if (argc > 7) printf("many\n"); else printf("few\n");
    if (b == 4294967295LL) printf("bad\n"); else printf("good\n");
    return 0;
}
