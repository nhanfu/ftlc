long long f(void) {
  long long s = 0;
  for (int i = 0; i < 10; i++) {
    s += (long long)i;
  }
  return s;
}
int main(void){ return (int)f(); }
