long long g;
void f(void) {
  for (int i = 0; i < 10; i++) {
    g += (long long)i;
    g += (long long)(i + 1);
  }
}
int main(void){ f(); return (int)g; }
