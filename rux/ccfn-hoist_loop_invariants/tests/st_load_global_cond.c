int arr[10];
int sink;
int f(int n) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (i > 100) t += arr[5];
    t += i;
  }
  return t;
}
int main(void) { return f(20); }
