int sum_div(int a, int b, int n) {
    int s = 0;
    for (int i = 0; i < n; i++)
        s += (a / b) + i;
    return s;
}
int main(void) { return sum_div(6, 2, 3); }
