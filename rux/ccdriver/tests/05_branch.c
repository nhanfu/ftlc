int main(void) {
  int x = 9;
  int y = 0;
  if (x > 10) y = 1;
  else if (x > 5) y = 2;
  else y = 3;
  y += (x & 1) ? 10 : 20;
  if (x != 0 && y > 10) y += 5;
  if (x == 0 || y == 0) y = 99;
  return y;
}
