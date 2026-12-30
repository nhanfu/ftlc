long long g;
void f(void) {
  long long s = 0;
  for (int i = 0; i < 10; i++) {
    g += (long long)(i * 2);
  }
  g += s;
}
int main(void){ f(); return (int)g; }
