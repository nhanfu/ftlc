int fixed(int x) {
    int s = 0;
    for (int i = 0; i < 10; i++) {
        s += x * i;
        if (i < 10) s ^= 1;
    }
    return s;
}
int main(int argc, char **argv) { return fixed(argc); }
