int f(unsigned long long x) {
  if (((x - 536870912ull) <= 536870911ull) || ((x - 0ull) <= 536870911ull)) return 1;
  return 0;
}
int main(void) { return f(2) + f(9) + f(1073741826); }
