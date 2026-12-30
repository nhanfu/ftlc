int max(int a, int b) { return a > b ? a : b; }
int absd(int x) { return x < 0 ? -x : x; }
int logic(int a, int b, int c) {
  return (a && b) + (a || c) + (!a) + ((a && b) || c);
}
int side(int x) { return x ? (x > 3 ? 10 : 20) : 30; }
int main(void) { return max(3, 7) + absd(-4) + logic(1, 0, 0) + side(5) + side(0); }
