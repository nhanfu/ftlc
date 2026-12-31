volatile int sink;
int f(int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        switch (i) { case 5 ... 9: sink = 1; break; default: s++; break; }
    }
    return s;
}
int main(void) { return f(12); }
