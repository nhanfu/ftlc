int main(void) {
  int x = 7;
  int r = 0;
  if (x > 10) r = 1;
  else if (x > 5) r = 2;
  else r = 3;
  int y = (x & 1) ? r * 10 : r * 20;
  if (y == 20 && x != 0) y += 3;
  if (x == 0 || y == 0) y = 99;
  return y;
}
