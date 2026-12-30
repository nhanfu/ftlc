long long g;
void f(void) {
  for (int i = 4; i < 12; i++) g += (long long)i;
}
int main(void){ f(); return (int)g; }
