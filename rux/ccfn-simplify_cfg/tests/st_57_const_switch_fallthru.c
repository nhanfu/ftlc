int g;
int f(void) {
  switch (2) {
    case 1: g = 1;
    case 2: g = g + 2;
    case 3: g = g + 3;
    default: g = g + 4;
  }
  return g;
}
int main(void) { return f(); }
