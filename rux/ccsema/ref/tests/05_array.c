int sum(int n) {
    int a[4];
    int i;
    int t = 0;
    for (i = 0; i < 4; i++)
        a[i] = i * n;
    for (i = 0; i < 4; i++)
        t += a[i];
    return t;
}

int main(void) {
    int grid[2][3];
    grid[1][2] = 7;
    return sum(2) + grid[1][2];
}
