static int weight[8] = {3, 1, 4, 1, 5, 9, 2, 6};
int f(int i, int x) {
  int w = weight[i & 7];
  if (x > 0) x = x * w + 1;
  else x = x - 2;
  return x;
}
int main(void) { return f(5, 3) + f(2, -1); }
