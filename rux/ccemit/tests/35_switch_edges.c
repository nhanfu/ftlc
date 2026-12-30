int sw(long x) {
  switch (x) {
    case 0L: return 1;
    case 1L: return 2;
    case 2147483647L: return 3;
    case 4294967295L: return 4;
    case 9223372036854775807L: return 5;
    case -1L: return 6;
    case -9223372036854775807L: return 7;
    default: return 9;
  }
}
int swc(char c) {
  switch (c) {
    case -128: return 10;
    case -1: return 11;
    case 0: return 12;
    case 127: return 13;
    default: return 14;
  }
}
int main(void) {
  long xs[8] = { 0, 1, 2147483647L, 4294967295L, 9223372036854775807L, -1, -9223372036854775807L, 42 };
  int s = 0;
  for (int i = 0; i < 8; i++) s += sw(xs[i]);
  char cs[5] = { -128, -1, 0, 127, 3 };
  for (int i = 0; i < 5; i++) s += swc(cs[i]);
  return s & 255;
}
