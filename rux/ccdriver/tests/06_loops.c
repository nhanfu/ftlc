int main(void) {
  int s = 0;
  for (int i = 0; i < 10; i++) {
    if (i == 4) continue;
    s += i * i;
  }
  int j = 0;
  while (j < 5) {
    j++;
    if (j == 3) break;
    s += j;
  }
  do {
    s += 2;
    j--;
  } while (j > 1);
  return s & 255;
}
