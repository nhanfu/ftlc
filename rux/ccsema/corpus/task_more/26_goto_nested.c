int main(void) {
  int i, j, s = 0;
  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      if (i * j > 4) goto out;
      s += i + j;
    }
  }
out:
  return s;
}
