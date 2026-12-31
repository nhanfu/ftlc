int f(int a) {
  int v0 = a + 1;
  int v1 = v0 + 1; int v2 = v1 + 1; int v3 = v2 + 1; int v4 = v3 + 1;
  int v5 = v4 + 1; int v6 = v5 + 1; int v7 = v6 + 1; int v8 = v7 + 1; int v9 = v8 + 1;
  int v10 = v9 + v0;
  return v10 * v10;
}
int main(void) { return f(1); }
