long long f(void) {
  unsigned long long s = 0;
  for (unsigned i = 0; i < 10; i++) s += (unsigned long long)i;
  return (long long)s;
}
int main(void){ return (int)f(); }
