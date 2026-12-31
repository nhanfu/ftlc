int add(int a, int b) {
  return a + b;
}
int one(int x) {
  return x + 1;
}
int twice(int x) {
  return x * 2;
}
int mixed(int a, int b) {
  return a - b;
}
int main(void) {
  return add(3, 4) + one(5) + twice(6) + mixed(1, 2) + mixed(1, 2);
}
