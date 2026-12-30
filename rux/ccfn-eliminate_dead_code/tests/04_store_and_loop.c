int sink;
int loop(int n) {
  int acc = 0;
  int dead = 1;
  for (int i = 0; i < n; ++i) {
    acc += i;
    dead = dead * 3 + i;
  }
  sink = acc;
  return acc & 255;
}
int main(void) { return loop(10); }
