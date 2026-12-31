int f(unsigned x) {
  if (((x - 536870912u) <= 536870911u) || ((x - 0u) <= 536870911u)) return 1;
  return 0;
}
int main(void) { return f(2) + f(9) + f(1073741826); }
