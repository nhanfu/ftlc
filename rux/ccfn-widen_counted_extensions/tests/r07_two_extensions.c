long long g;
void f(void) {
  long long s = 0, t = 0;
  for (int i = 0; i < 10; i++) {
    s += (long long)i;
    t += (long long)(i * 2);
  }
  g = s + t;
}
int main(void){ f(); return (int)g; }
