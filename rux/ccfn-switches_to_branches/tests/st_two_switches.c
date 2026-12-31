volatile int sink;
int f(int x, int y) {
    switch (x) { case 7: sink = 1; break; default: sink = 2; break; }
    switch (y) { case 4 ... 6: sink = 3; break; default: sink = 4; break; }
    return 0;
}
int main(void) { return f(0, 0); }
