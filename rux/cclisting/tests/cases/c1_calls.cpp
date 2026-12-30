int sq(int x) { return x * x; }
int sum(int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s += sq(i);
    return s;
}
int main() { return sum(10); }
