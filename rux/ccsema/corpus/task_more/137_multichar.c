int f(void) {
  int a = 'ab';
  int b = '\xff\x01';
  return (a & 255) + (b & 255);
}
int main(void) { return f(); }
