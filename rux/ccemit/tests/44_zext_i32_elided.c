__attribute__((noinline)) unsigned f(int x) { return (signed char)x; }
int main(void) {
  long v = (long)f(255);
  return v == 4294967295L ? 0 : 1;
}
