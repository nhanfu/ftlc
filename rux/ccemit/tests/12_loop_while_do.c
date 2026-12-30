int main(void) {
  int j = 0;
  int s = 0;
  while (j < 10) {
    j++;
    if (j == 4) break;
    s += j;
  }
  do {
    s += 3;
    j--;
  } while (j > 5);
  return s & 255;
}
