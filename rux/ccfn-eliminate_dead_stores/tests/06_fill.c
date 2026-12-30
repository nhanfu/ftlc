int p(int a) {
    int q[8];
    q[0] = a;
    q[7] = a;
    q[0] = 1;
    return q[7];
}
int main(void) { return p(6); }
