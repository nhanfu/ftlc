extern "C" int puts(const char*);
extern "C" int printf(const char*, ...);
int counts[4] = {1, 2, 3, 4};
const char* names[3] = {"zero", "one", "two"};
int pick(int k) {
    switch (k) {
    case 0: puts("a"); return 10;
    case 1: return counts[0]+21;
    case 2: puts("bb"); return 32;
    case 3: return 43*k;
    case 4: return printf("%d\n",k);
    case 5: return 65;
    case 6: puts("seven"); return 76;
    case 7: return 87;
    case 8: return 98;
    case 9: return 99+counts[k-7];
    default: return 0;
    }
}
int main(int argc, char** argv) { puts(names[argc % 3]); return pick(argc); }
